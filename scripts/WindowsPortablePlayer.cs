using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Diagnostics;
using System.Drawing;
using System.IO;
using System.Net;
using System.Security.Cryptography;
using System.Threading.Tasks;
using System.Windows.Forms;

internal sealed class PlayerSetup : Form
{
    private readonly string application = AppDomain.CurrentDomain.BaseDirectory;
    private readonly string profile;
    private readonly string bundle;
    private readonly TextBox details = new TextBox { Multiline = true, ReadOnly = true, ScrollBars = ScrollBars.Vertical, Dock = DockStyle.Fill };
    private readonly Button browse = new Button { Text = "Choose game disc…", AutoSize = true };
    private readonly Button patch = new Button { Text = "I have a Japanese disc…", AutoSize = true };
    private readonly Button play = new Button { Text = "Open game launcher", AutoSize = true };
    private readonly Button source = new Button { Text = "Open code folder", AutoSize = true };
    private readonly TableLayoutPanel buildActivity = new TableLayoutPanel { AutoSize = true, Dock = DockStyle.Fill, ColumnCount = 1, RowCount = 2, Visible = false };
    private readonly Label buildStage = new Label { AutoSize = true, MaximumSize = new Size(430, 0) };
    private readonly ProgressBar buildMotion = new ProgressBar { Dock = DockStyle.Fill, Height = 12, Style = ProgressBarStyle.Marquee, MarqueeAnimationSpeed = 0, AccessibleName = "Build activity" };
    private readonly IContainer components = new Container();
    private readonly ToolTip tips;
    private bool busy;

    private string Disc { get { return Path.Combine(bundle, "game.mtgdisc"); } }
    private bool Imported { get { return File.Exists(Disc) && File.Exists(Disc + ".inventory.json"); } }
    private string Kit { get { return Path.Combine(application, "Native Kit"); } }
    private bool BuildsLocally { get { return File.Exists(Path.Combine(Kit, "recipe.json")); } }
    private readonly string player;
    private string GeneratedSource { get { return Path.Combine(Path.GetDirectoryName(player), "Generated Source"); } }

    internal PlayerSetup()
    {
        tips = new ToolTip(components);
        profile = Environment.GetEnvironmentVariable("MTG_PORTABLE_TEST_PROFILE") ??
            Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData), "MTG Dreamcast Recomp");
        bundle = Path.Combine(profile, "Imported Game");
        player = ResolvePlayer();
        Text = "Magic: The Gathering — Player Setup";
        Font = SystemFonts.MessageBoxFont;
        ClientSize = new Size(620, 320);
        MinimumSize = new Size(520, 280);
        StartPosition = FormStartPosition.CenterScreen;
        var layout = new TableLayoutPanel { Dock = DockStyle.Fill, Padding = new Padding(18), RowCount = 5, ColumnCount = 1 };
        layout.RowStyles.Add(new RowStyle(SizeType.AutoSize));
        layout.RowStyles.Add(new RowStyle(SizeType.Percent, 100));
        layout.RowStyles.Add(new RowStyle(SizeType.AutoSize));
        layout.RowStyles.Add(new RowStyle(SizeType.AutoSize));
        layout.RowStyles.Add(new RowStyle(SizeType.AutoSize));
        var inputs = new FlowLayoutPanel { AutoSize = true, Dock = DockStyle.Fill };
        inputs.Controls.AddRange(new Control[] { browse, patch });
        var buttons = new FlowLayoutPanel { AutoSize = true, Dock = DockStyle.Fill };
        buttons.Controls.AddRange(new Control[] { play, source });
        layout.Controls.Add(new Label {
            Text = "Choose your English v1.2 game disc (.gdi), or select the Japanese disc option for help applying the English patch. Keep all six tracks beside the .gdi.",
            MaximumSize = new Size(440, 0),
            AutoSize = true, Margin = new Padding(0, 0, 0, 12)
        }, 0, 0);
        layout.Controls.Add(details, 0, 1);
        buildActivity.Controls.Add(buildStage, 0, 0);
        buildActivity.Controls.Add(buildMotion, 0, 1);
        layout.Controls.Add(buildActivity, 0, 2);
        layout.Controls.Add(inputs, 0, 3);
        layout.Controls.Add(buttons, 0, 4);
        Controls.Add(layout);
        SetHint(browse, "Choose the .gdi file. Setup finds the tracks and makes a local copy for future launches.");
        SetHint(patch, "Get or verify the English v1.2 patch and follow the steps to create a separate English disc copy.");
        SetHint(source, "For developers. Opens the C++ files created when this game was built.");
        browse.Click += async delegate { await ChooseAndImport(); };
        patch.Click += async delegate {
            using (var guide = new EnglishPatchGuide()) {
                if (guide.ShowDialog(this) != DialogResult.OK) return;
            }
            await ChooseAndImport();
        };
        play.Click += async delegate { await BuildAndOpenGame(); };
        source.Click += delegate {
            try { using (Process.Start(new ProcessStartInfo { FileName = GeneratedSource, UseShellExecute = true })) { } }
            catch (Exception error) { ShowMessage(error.Message); }
        };
        FormClosing += delegate(object sender, FormClosingEventArgs args) {
            if (busy && args.CloseReason == CloseReason.UserClosing)
                args.Cancel = true;
        };
        RefreshButtons();
        ShowMessage(Imported ? ReadyMessage()
                             : "Choose your game disc to begin. Setup will copy its files and leave the originals intact." +
                               Environment.NewLine + "Import and build work without Vulkan. To open the launcher and play, use a graphics driver with Vulkan support.");
    }

    private void SetHint(Button button, string message)
    {
        tips.SetToolTip(button, message);
        button.AccessibleDescription = message;
    }

    protected override void Dispose(bool disposing)
    {
        if (disposing) components.Dispose();
        base.Dispose(disposing);
    }

    private void RefreshButtons()
    {
        browse.Enabled = !busy && !Directory.Exists(bundle);
        patch.Enabled = browse.Enabled;
        play.Enabled = !busy && Imported;
        source.Visible = BuildsLocally;
        source.Enabled = !busy && File.Exists(Path.Combine(GeneratedSource, "mtg.cpp"));
        bool needsBuild = BuildsLocally && !File.Exists(player);
        play.Text = needsBuild ? "Build game" : "Open game launcher";
        SetHint(play, needsBuild
            ? "Creates the Windows game on this PC. The first build takes several minutes and opens the launcher when ready."
            : "Opens the game launcher using your local copy. Choose Start Game there.");
        if (!busy && Directory.Exists(bundle) && !Imported)
            ShowMessage("The existing import is incomplete. Keep a backup and move that folder before trying again.");
    }

    private void ShowMessage(string message) { details.AppendText(message + Environment.NewLine); }

    private string ReadyMessage()
    {
        return BuildsLocally && !File.Exists(player)
            ? "Your local game copy is ready. Choose Build game. The first build takes several minutes and opens the launcher when ready."
            : "Your local game copy is ready. Open the game launcher, then choose Start Game.";
    }

    private string ResolvePlayer()
    {
        const string name = "magic-the-gathering-recomp.exe";
        if (!BuildsLocally) return Path.Combine(application, name);
        using (var sha = SHA256.Create())
        using (var recipe = File.OpenRead(Path.Combine(Kit, "recipe.json"))) {
            var version = BitConverter.ToString(sha.ComputeHash(recipe)).Replace("-", "").ToLowerInvariant();
            return Path.Combine(profile, "Native Player", version, name);
        }
    }

    private string Pick(string title, string filter)
    {
        using (var dialog = new OpenFileDialog { Title = title, Filter = filter, CheckFileExists = true })
            return dialog.ShowDialog(this) == DialogResult.OK ? dialog.FileName : null;
    }

    private async Task ChooseAndImport()
    {
        var gdi = Pick("Choose your English v1.2 game disc", "Dreamcast disc file (*.gdi)|*.gdi");
        if (gdi == null) return;
        busy = true;
        RefreshButtons();
        details.Clear();
        var progress = new Progress<string>(ShowMessage);
        try {
            var missing = await Task.Run(() => RunTool("PortableGuiImport.py", new[] { "check", gdi }, null));
            var args = new List<string> { "import", gdi, bundle };
            foreach (var name in missing.Split(new[] { '\r', '\n' }, StringSplitOptions.RemoveEmptyEntries)) {
                var file = Pick("Locate missing track " + name, "Dreamcast tracks (*.bin;*.raw)|*.bin;*.raw");
                if (file == null) {
                    ShowMessage("Import cancelled. No source files changed.");
                    return;
                }
                args.Add(file);
            }
            Directory.CreateDirectory(profile);
            await Task.Run(() => RunTool("PortableGuiImport.py", args.ToArray(), progress));
            ShowMessage(ReadyMessage());
        } catch (Exception error) { ShowMessage(error.Message); }
        finally { busy = false; RefreshButtons(); }
    }

    private static string Quote(string text) { return "\"" + text.TrimEnd('\\') + "\""; }

    private string RunTool(string script, string[] args, IProgress<string> progress)
    {
        var arguments = new List<string> { "-X", "utf8", "-B", "-u", Quote(Path.Combine(application, "scripts", script)) };
        foreach (var arg in args) arguments.Add(Quote(arg));
        var info = new ProcessStartInfo {
            FileName = Path.Combine(application, "python", "python.exe"),
            Arguments = String.Join(" ", arguments), WorkingDirectory = application,
            UseShellExecute = false, CreateNoWindow = true,
            RedirectStandardOutput = true, RedirectStandardError = true,
            StandardOutputEncoding = System.Text.Encoding.UTF8, StandardErrorEncoding = System.Text.Encoding.UTF8
        };
        using (var process = Process.Start(info)) {
            var stdout = new System.Text.StringBuilder();
            process.OutputDataReceived += delegate(object sender, DataReceivedEventArgs eventArgs) {
                if (eventArgs.Data == null) return;
                if (progress != null && !eventArgs.Data.StartsWith("hook ", StringComparison.Ordinal))
                    progress.Report(eventArgs.Data);
                stdout.AppendLine(eventArgs.Data);
            };
            process.BeginOutputReadLine();
            string errors = process.StandardError.ReadToEnd();
            process.WaitForExit();
            if (process.ExitCode != 0)
                throw new InvalidOperationException(errors.Trim().Length == 0 ? "Setup could not finish." : errors.Trim());
            return stdout.ToString();
        }
    }

    private void ShowBuildProgress(string message)
    {
        ShowMessage(message);
        // The compiler does not report a percentage. Display its stage and animate while it works.
        switch (message) {
            case "Translate game code…":
                buildStage.Text = "Build step 1 of 3 · Preparing game code";
                break;
            case "Compile game code…":
                buildStage.Text = "Build step 2 of 3 · Compiling game code. This can take several minutes.";
                break;
            case "Link local player…":
                buildStage.Text = "Build step 3 of 3 · Creating the Windows game";
                break;
        }
    }

    private async Task BuildAndOpenGame()
    {
        if (!Imported) { RefreshButtons(); return; }
        busy = true;
        RefreshButtons();
        try {
            if (BuildsLocally && !File.Exists(player)) {
                ShowMessage("Building the player from your imported copy…");
                buildStage.Text = "Starting the build…";
                buildActivity.Visible = true;
                buildMotion.MarqueeAnimationSpeed = 35;
                Directory.CreateDirectory(Path.GetDirectoryName(Path.GetDirectoryName(player)));
                var compiler = Path.Combine(application, "Toolchain", "bin", "x86_64-w64-mingw32-clang++.exe");
                var progress = new Progress<string>(ShowBuildProgress);
                await Task.Run(() => RunTool("Build-LocalNativePlayer.py",
                    new[] { "portable-build", Kit, Disc, compiler, player }, progress));
                ShowMessage("Build complete. Opening the game launcher…");
            }
            var info = new ProcessStartInfo {
                FileName = Path.Combine(application, "python", "python.exe"),
                WorkingDirectory = application,
                Arguments = "-X utf8 -B -u " + Quote(Path.Combine(application, "scripts", "Prepare-WindowsLauncher.py")) +
                    " --standalone-play --install " + Quote(Path.Combine(application, ".")) +
                    " --data " + Quote(Path.Combine(profile, ".")),
                UseShellExecute = false, CreateNoWindow = true
            };
            using (Process.Start(info)) { }
        } catch (Exception error) { ShowMessage(error.Message); }
        finally {
            buildMotion.MarqueeAnimationSpeed = 0;
            buildActivity.Visible = false;
            busy = false;
            RefreshButtons();
        }
    }

    private static int RunLauncherCommand(string[] args)
    {
        try {
            var root = AppDomain.CurrentDomain.BaseDirectory;
            bool reportPlay = args[0] == "--launcher-play";
            var arguments = new List<string> {
                "-X", "utf8", "-B", "-u", Quote(Path.Combine(root, "scripts", "Prepare-WindowsLauncher.py")),
                // Add a dot so the quoted Windows base path never ends in a backslash.
                Quote("--install=" + Path.Combine(root, "."))
            };
            if (reportPlay) arguments.Add("--play");
            for (var i = 1; i < args.Length; i++) {
                if (!args[i].StartsWith("--data=", StringComparison.Ordinal) &&
                    !args[i].StartsWith("--game=", StringComparison.Ordinal)) {
                    throw new ArgumentException("Expected a launcher data path or a GDI path.");
                }
                // Windows paths cannot contain a quote. Adding a dot preserves
                // a trailing directory separator through the existing argument quoting.
                var arg = args[i];
                if (arg.Contains("\"")) throw new ArgumentException("Invalid quote in launcher path.");
                arguments.Add(Quote(arg.EndsWith("\\", StringComparison.Ordinal) ? arg + "." : arg));
            }
            var info = new ProcessStartInfo {
                FileName = Path.Combine(root, "python", "python.exe"),
                WorkingDirectory = root,
                Arguments = String.Join(" ", arguments),
                UseShellExecute = false,
                CreateNoWindow = true,
                RedirectStandardOutput = true,
                RedirectStandardError = true,
                StandardOutputEncoding = System.Text.Encoding.UTF8,
                StandardErrorEncoding = System.Text.Encoding.UTF8
            };
            using (var child = Process.Start(info)) {
                // A windowed executable does not automatically forward the
                // Python process's streams to the caller's launcher pipes.
                child.OutputDataReceived += delegate(object sender, DataReceivedEventArgs line) {
                    if (!reportPlay && line.Data != null) Console.Out.WriteLine(line.Data);
                };
                child.ErrorDataReceived += delegate(object sender, DataReceivedEventArgs line) {
                    if (line.Data != null &&
                        (!reportPlay || line.Data == "Run Easy Setup or Finish the Update before playing this version."))
                        Console.Error.WriteLine(line.Data);
                };
                child.BeginOutputReadLine();
                child.BeginErrorReadLine();
                child.WaitForExit();
                if (reportPlay && child.ExitCode != 0)
                    Console.Error.WriteLine("Play ended unexpectedly. Check Support Reports in the game profile.");
                return child.ExitCode;
            }
        } catch (Exception error) {
            Console.Error.WriteLine(args[0] == "--launcher-play"
                ? "Play could not start. Check setup and try again."
                : error.Message);
            return 1;
        }
    }

    [STAThread]
    private static int Main(string[] args)
    {
        if (args.Length > 0 && (args[0] == "--launcher-prepare" || args[0] == "--launcher-play"))
            return RunLauncherCommand(args);

        Application.EnableVisualStyles();
        Application.SetCompatibleTextRenderingDefault(false);
        Application.Run(new PlayerSetup());
        return 0;
    }
}

internal sealed class EnglishPatchGuide : Form
{
    private const string FileName = "MagicEnPatch1.2.dcp";
    private const long FileSize = 245400933;
    private const string Sha256 = "76fdd8d183343bc074cbb5c474536ee7293cd98dfd226cb84fbfee4dede00427";
    private const string Project = "https://github.com/AstraleAmalthea/MagicTheGatheringDreamcastENG/releases/";
    private const string Patcher = "https://github.com/DerekPascarella/UniversalDreamcastPatcher/releases/tag/2.1.9";
    private readonly Button download = new Button { Text = "Download English patch…", AutoSize = true };
    private readonly Button verify = new Button { Text = "Verify a patch I have…", AutoSize = true };
    private readonly Button choose = new Button { Text = "Choose patched GDI…", AutoSize = true, DialogResult = DialogResult.OK };
    private readonly Label status = new Label { AutoSize = true, MaximumSize = new Size(570, 0) };
    private bool busy;

    internal EnglishPatchGuide()
    {
        Text = "Create an English game disc copy";
        Font = SystemFonts.MessageBoxFont;
        StartPosition = FormStartPosition.CenterParent;
        ClientSize = new Size(650, 390);
        MinimumSize = new Size(520, 320);
        var layout = new FlowLayoutPanel {
            Dock = DockStyle.Fill, Padding = new Padding(16), AutoScroll = true,
            FlowDirection = FlowDirection.TopDown, WrapContents = false
        };
        var actions = new FlowLayoutPanel { AutoSize = true };
        actions.Controls.AddRange(new Control[] { download, verify });
        status.Text = "The patch is optional. Choose patched GDI if you already created an English v1.2 copy.";
        layout.Controls.AddRange(new Control[] {
            new Label { AutoSize = true, Text = "English v1.2 by AstraleAmalthea (AstralLee)" },
            Link("Official v1.2 release and credits", Project + "tag/patchrelease3"),
            new Label { AutoSize = true, Text = "1. Get or verify MagicEnPatch1.2.dcp (245 MB download)." },
            actions,
            new Label { AutoSize = true, MaximumSize = new Size(450, 0), Text =
                "2. Open Universal Dreamcast Patcher. On Apply Patch, select your Japanese v1.011 .gdi and the verified .dcp. Choose GDI as the output format and a different folder for the English copy." },
            Link("Get Universal Dreamcast Patcher (separate download)", Patcher),
            new Label { AutoSize = true, MaximumSize = new Size(450, 0), Text =
                "3. Click Apply Patch in the patcher. Return here and choose the new English .gdi. Keep its six tracks beside it so setup can verify and import it." },
            choose, status
        });
        Controls.Add(layout);
        download.Click += async delegate { await GetPatch(); };
        verify.Click += async delegate { await CheckExistingPatch(); };
        FormClosing += delegate(object sender, FormClosingEventArgs args) {
            if (busy && args.CloseReason == CloseReason.UserClosing) args.Cancel = true;
        };
    }

    private LinkLabel Link(string label, string address)
    {
        var link = new LinkLabel { Text = label, AutoSize = true };
        link.LinkClicked += delegate {
            try { using (Process.Start(new ProcessStartInfo { FileName = address, UseShellExecute = true })) { } }
            catch (Exception error) { status.Text = error.Message; }
        };
        return link;
    }

    private async Task GetPatch()
    {
        if (MessageBox.Show(this,
            "Download MagicEnPatch1.2.dcp (245 MB) from AstraleAmalthea’s official GitHub release? Setup will check the file and save it in the folder you choose.",
            "Download the English patch?", MessageBoxButtons.YesNo, MessageBoxIcon.Question, MessageBoxDefaultButton.Button2) != DialogResult.Yes)
            return;
        using (var picker = new FolderBrowserDialog { Description = "Choose where to save the verified English patch" }) {
            if (picker.ShowDialog(this) != DialogResult.OK) return;
            string destination = Path.Combine(picker.SelectedPath, FileName);
            await RunPatchTask("Downloading and verifying the English patch…", () => DownloadPatch(destination));
        }
    }

    private async Task CheckExistingPatch()
    {
        using (var picker = new OpenFileDialog { Title = "Select your English v1.2 patch", Filter = "Dreamcast patch (*.dcp)|*.dcp", CheckFileExists = true }) {
            if (picker.ShowDialog(this) != DialogResult.OK) return;
            string file = picker.FileName;
            await RunPatchTask("Verifying the selected patch…", () => { using (var input = File.OpenRead(file)) CopyAndVerify(input, Stream.Null, FileSize, Sha256); });
        }
    }

    private async Task RunPatchTask(string message, Action action)
    {
        status.Text = message;
        busy = true;
        download.Enabled = verify.Enabled = choose.Enabled = false;
        try {
            await Task.Run(action);
            status.Text = "English v1.2 patch verified. Use it in Universal Dreamcast Patcher, then choose the new English GDI here.";
        } catch (Exception error) {
            status.Text = "The patch could not be verified. " + error.Message;
        } finally {
            busy = false;
            download.Enabled = verify.Enabled = choose.Enabled = true;
        }
    }

    private static void DownloadPatch(string destination)
    {
        if (File.Exists(destination))
            throw new IOException("That folder already has a patch with this name. Verify the existing file or choose a different folder.");
        // This wizard is built with .NET Framework's compiler. Use HTTPS with TLS 1.2
        // explicitly so the runtime cannot fall back to legacy framework defaults.
        ServicePointManager.SecurityProtocol = SecurityProtocolType.Tls12;
        var request = (HttpWebRequest)WebRequest.Create(Project + "download/patchrelease3/" + FileName);
        request.Timeout = request.ReadWriteTimeout = 30000;
        var temporary = destination + "." + Guid.NewGuid().ToString("N") + ".partial";
        try {
            using (var result = (HttpWebResponse)request.GetResponse()) {
                if (result.ResponseUri.Scheme != Uri.UriSchemeHttps || result.StatusCode != HttpStatusCode.OK ||
                    (result.ContentLength >= 0 && result.ContentLength != FileSize))
                    throw new IOException("GitHub returned an unexpected download. Try the official release page.");
                using (var input = result.GetResponseStream())
                using (var output = new FileStream(temporary, FileMode.CreateNew, FileAccess.Write, FileShare.None))
                    CopyAndVerify(input, output, FileSize, Sha256);
            }
            // Keep existing files and expose the download only after SHA-256 verification.
            File.Move(temporary, destination);
        } finally { File.Delete(temporary); }
    }

    internal static void CopyAndVerify(Stream input, Stream output, long length, string expectedSha256)
    {
        var buffer = new byte[65536];
        long total = 0;
        using (var sha = SHA256.Create()) {
            int read;
            while ((read = input.Read(buffer, 0, buffer.Length)) != 0) {
                total += read;
                if (total > length) throw new IOException("Unexpected patch size.");
                sha.TransformBlock(buffer, 0, read, buffer, 0);
                output.Write(buffer, 0, read);
            }
            sha.TransformFinalBlock(buffer, 0, 0);
            if (total != length || !String.Equals(BitConverter.ToString(sha.Hash).Replace("-", ""),
                expectedSha256, StringComparison.OrdinalIgnoreCase))
                throw new IOException("The file does not match the official English v1.2 patch.");
        }
    }
}
