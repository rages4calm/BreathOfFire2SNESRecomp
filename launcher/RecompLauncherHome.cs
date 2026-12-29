using Companion.Launcher.Core;

/// <summary>
/// A copy that RecompLauncher installed. An update there replaces the program files, so the player's own files (config.ini,
/// keybinds.ini, saves\, the sign-in, music\ ...) are in the data folder it names in RECOMPLAUNCHER_DATA, where the game has
/// kept them with --data-dir since the first release. There the "game folder" of this launcher is that data folder, and only
/// what a release ships (the game itself, config.default.ini, assets\, languages\, archipelago\) is read beside the launcher.
/// Everywhere else both are one folder and nothing here does anything.
/// </summary>
public static class RecompLauncherHome
{
    /// <summary>The ROM the player already chose in RecompLauncher (--rom).</summary>
    public static string? Rom { get; set; }
    /// <summary>The folder with the program files; the tests set it.</summary>
    public static string Install { get; set; } = AppContext.BaseDirectory;

    /// <summary>RecompLauncher's data folder, or null for every other copy. Also null for a launcher that is inside that data
    /// folder: there the AppImage of 0.5.14 and older put a whole game with its saves, which goes on as it is.</summary>
    public static string? Data =>
        !HostPlatform.Mobile && RecompLauncherEnvironment.DataDirectory() is { } data && !Inside(Install, data) ? data : null;

    /// <summary>Where the files a release ships are, for the player's folder <paramref name="folder"/>.</summary>
    public static string Shipped(string folder) => Data is { } data && GameAdapter.SamePath(folder, data) ? Install : folder;

    /// <summary>What the game has to be told so that it uses the same folder as this launcher.</summary>
    public static string[] Arguments(string folder) => Data is { } data && GameAdapter.SamePath(folder, data) ? new[] { "--data-dir", folder } : Array.Empty<string>();

    private static bool Inside(string path, string folder) =>
        (Path.GetFullPath(path).TrimEnd('\\', '/') + Path.DirectorySeparatorChar).StartsWith(Path.GetFullPath(folder).TrimEnd('\\', '/') + Path.DirectorySeparatorChar,
            OperatingSystem.IsWindows() ? StringComparison.OrdinalIgnoreCase : StringComparison.Ordinal);
}
