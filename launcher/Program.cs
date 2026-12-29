using Companion.Launcher.Windows;

internal static class Program
{
    /// <summary>--game FOLDER opens on another copy of the game; otherwise the folder this launcher sits in (or the saved one).</summary>
    [STAThread]
    private static int Main(string[] args)
    {
        string? game = null;
        var rest = new List<string>();
        for (var i = 0; i < args.Length; i++)
            if (args[i] == "--game" && i + 1 < args.Length) game = args[++i];
            else if (args[i] == "--rom" && i + 1 < args.Length) RecompLauncherHome.Rom = args[++i];
            else if (args[i] != "--companion") rest.Add(args[i]);   // that one is for packaging/linux/AppRun
        var adapter = new GameAdapter(gameFolder: game);
        ToolWords.Watch(adapter);
        return CompanionApplication.Run(adapter, rest.ToArray());
    }
}
