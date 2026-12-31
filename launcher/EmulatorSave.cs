using System.Buffers.Binary;
using System.Text.Json;
using Companion.Launcher.Core;

/// <summary>
/// "Add a save from an emulator": takes a plain battery save (.srm, .sav) and makes it the game's own. The kit's "Add a
/// backup from a file" only takes its own zips, and on Android nobody can reach the saves folder by hand (issue 33).
/// </summary>
public static class EmulatorSave
{
    public const string ToolId = "saves.add";
    public const string Title = "Add a save from an emulator";
    /// <summary>The cartridge's 8 KB: four parts of 2 KB, three of them saves. Each begins with the sum of its other 16-bit words, then a tag.</summary>
    private const int Size = 0x2000, Slot = 0x800, Largest = 0x20000 + 0x200;
    private static ReadOnlySpan<byte> Original => "SAN!BOF2"u8;
    /// <summary>Written by the translations that bring their own code (src/bof2_system.c). They do not read the original's, nor it theirs.</summary>
    private static ReadOnlySpan<byte> OwnCode => "D4S!BOF2"u8;

    /// <summary>The 8 KB to write and how many saves they hold, or why this file cannot be used in this language.</summary>
    public static (byte[]? Save, int Count, string Problem) Read(byte[] file, Translations.Entry? language)
    {
        if (file.Length < Size || file.Length > Largest) return (null, 0, NotOne);
        var save = file[..Size];   // some emulators write a larger file and leave the rest empty
        int here = 0, other = 0, damaged = 0;
        for (var at = 0; at + Slot <= Size; at += Slot)
        {
            var slot = save.AsSpan(at, Slot);
            var original = slot[2..].StartsWith(Original);
            if (!original && !slot[2..].StartsWith(OwnCode)) continue;
            var sum = 0;
            for (var i = 2; i < Slot; i += 2) sum += BinaryPrimitives.ReadUInt16LittleEndian(slot[i..]);
            if ((sum & 0xFFFF) != BinaryPrimitives.ReadUInt16LittleEndian(slot)) damaged++;
            else if (original == language is not { OwnCode: true }) here++;
            else other++;
        }
        if (here > 0) return (save, here, "");
        if (other > 0) return (null, 0, language is { OwnCode: true }
            ? $"That save is from the original game, or from a translation built on it. {language.Name} cannot read it. Choose the language it was made in first, then add it again."
            : "That save is from Ryusui's translation or another one with its own code, and this language cannot read it. Choose the language it was made in first, then add it again.");
        return (null, 0, damaged > 0 ? "The saves in that file are damaged: the game would not load them." : NotOne);
    }

    private const string NotOne = "That is not a Breath of Fire II battery save. It has to be the emulator's .srm or .sav file, 8 KB, not packed and not a save state.";
}

public sealed partial class GameAdapter
{
    private IEnumerable<LauncherTool> SaveTools => new[]
    {
        new LauncherTool(EmulatorSave.ToolId, EmulatorSave.Title,
            "Takes a normal battery save (.srm or .sav) of Breath of Fire II and puts it in place of the save of the language you play in. The saves you have now are backed up first; the Saves page brings them back. Save states from emulators do not work.",
            AddEmulatorSaveAsync, RequiresCleanDraft: false),
    };

    /// <summary>Android only: the app's folders in the system's Files app, which many devices leave out of the app list.</summary>
    private static IEnumerable<LauncherTool> FileTools => HostPlatform.ShowFiles is not { } show ? Array.Empty<LauncherTool>() : new[]
    {
        new LauncherTool("files.open", "Open the saves folder",
            "Opens Android's Files app on this app's own folders: saves, backups, music, palette packs and logs. Copy them out or put files in, but close the game first. In the Files app they are in the side menu under Breath of Fire II.",
            _ => Task.FromResult(show("saves") ? LauncherToolResult.Success("The folder is open in the Files app.")
                : LauncherToolResult.Failure("This device has no Files app that can show it. On the Saves page you can still save a copy elsewhere and add a backup from a file.")),
            RequiresCleanDraft: false),
    };

    private async Task<LauncherToolResult> AddEmulatorSaveAsync(LauncherToolContext context)
    {
        var folder = CurrentFolder(context.Profile);
        var values = ReadSettings(context.Profile).Values;
        var language = Translations.Find(Chosen(values));
        if (language is not null && CurrentRom(context.Profile) is { Length: > 0 } rom && !HasPatch(context.Profile, rom, language.Code)) language = null;   // without its patch the game plays in English
        // Each of these keeps saves of its own, one folder for each seed or room.
        if (Conflicts.OwnSaves(values) is { } name) return LauncherToolResult.Failure($"Turn off {name} first. It has its own saves, and a save from outside does not fit them.");
        if (GameProcess.IsRunning(folder)) return LauncherToolResult.Failure("Close the game first. It would write its own save over this one.");
        if (await PickSaveAsync(context.Owner) is not { } path) return LauncherToolResult.Success("Nothing was changed.");
        try
        {
            if (new FileInfo(path).Length > 16 * 1024 * 1024) return LauncherToolResult.Failure(EmulatorSave.Read(Array.Empty<byte>(), language).Problem);
            var (save, count, problem) = EmulatorSave.Read(File.ReadAllBytes(path), language);
            if (save is null) return LauncherToolResult.Failure(problem);
            var backup = SaveBackups.Create(SaveSources(context.Profile), BackupDirectory(context.Profile), automatic: false);
            var target = Path.Combine(folder, "saves", language?.Code ?? "", "save.srm");
            Directory.CreateDirectory(Path.GetDirectoryName(target)!);
            var temporary = target + ".tmp";
            try { File.WriteAllBytes(temporary, save); File.Move(temporary, target, overwrite: true); }
            finally { if (File.Exists(temporary)) File.Delete(temporary); }
            return LauncherToolResult.Success($"Added: {(count == 1 ? "1 save" : $"{count} saves")} for {Translations.NameOf(language?.Code ?? Translations.English)}. Press Play and choose Continue in the game."
                + (Conflicts.On(values, "game.resume") ? " The game resumes where you left off, so go to the title screen first." : "")
                + (backup is null ? "" : " The saves you had are backed up on the Saves page."));
        }
        catch (Exception error) when (error is IOException or UnauthorizedAccessException) { return LauncherToolResult.Failure("The save could not be added: " + error.Message); }
        finally { if (HostPlatform.Mobile) File.Delete(path); }   // the picker's private copy
    }

    private static async Task<string?> PickSaveAsync(object? owner)
    {
        const string title = "Choose the emulator's save";
        if (HostPlatform.PickSave is { } pick) return await pick(owner, title);
#if WINDOWS
        if (owner is IWin32Window window)
        {
            using var dialog = new OpenFileDialog { Title = title, Filter = "Battery saves (*.srm;*.sav)|*.srm;*.sav|All files (*.*)|*.*" };
            return dialog.ShowDialog(window) == DialogResult.OK ? dialog.FileName : null;
        }
#endif
        return null;
    }
}
