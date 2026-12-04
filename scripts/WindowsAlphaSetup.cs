using System;
using System.Diagnostics;
using System.Drawing;
using System.IO;
using System.Windows.Forms;

// This offline setup front end builds the port, then opens Dreamcomp's launcher.
internal sealed class WindowsAlphaSetup : Form
{
    private readonly TextBox disc = new TextBox { Dock = DockStyle.Fill };
    private readonly TextBox log = new TextBox {
        Dock = DockStyle.Fill, Multiline = true, ReadOnly = true, ScrollBars = ScrollBars.Vertical
    };
    private readonly Button build = new Button { Text = "Build game", AutoSize = true };
    private readonly Button play = new Button { Text = "Open launcher", AutoSize = true };
    private readonly string root = AppDomain.CurrentDomain.BaseDirectory;
    private Process task;

    [STAThread]
    private static void Main()
    {
        Application.EnableVisualStyles();
        Application.SetCompatibleTextRenderingDefault(false);
        Application.Run(new WindowsAlphaSetup());
    }

    private WindowsAlphaSetup()
    {
        Text = "Magic: The Gathering — Windows Alpha Setup";
        ClientSize = new Size(660, 420);
        MinimumSize = new Size(580, 350);
        Font = SystemFonts.MessageBoxFont;
        var layout = new TableLayoutPanel { Dock = DockStyle.Fill, Padding = new Padding(12), ColumnCount = 2 };
        layout.ColumnStyles.Add(new ColumnStyle(SizeType.Percent, 100));
        layout.ColumnStyles.Add(new ColumnStyle(SizeType.AutoSize));
        Controls.Add(layout);

        var profile = new Label { Text = "Supported input: English-patched v1.2 GDI", AutoSize = true };
        layout.Controls.Add(profile, 0, 0);
        layout.SetColumnSpan(profile, 2);
        var browse = new Button { Text = "Browse GDI…", AutoSize = true };
        browse.Click += delegate {
            using (var dialog = new OpenFileDialog { Filter = "Dreamcast GDI (*.gdi)|*.gdi" })
                if (dialog.ShowDialog(this) == DialogResult.OK) disc.Text = dialog.FileName;
        };
        layout.Controls.Add(disc, 0, 1);
        layout.Controls.Add(browse, 1, 1);

        var buttons = new FlowLayoutPanel { AutoSize = true, Dock = DockStyle.Fill };
        var help = new Button { Text = "Build requirements", AutoSize = true };
        var patch = new Button { Text = "Starting from Japanese?", AutoSize = true };
        help.Click += delegate { MessageBox.Show(this,
            "Install the prerequisites listed in docs/ALPHA.md: Git, Python, CMake, Ninja, Visual Studio 2022 C++ and Clang tools, and the Vulkan SDK.", Text); };
        patch.Click += delegate {
            MessageBox.Show(this,
                "Open Universal Dreamcast Patcher and choose Apply Patch. Select your Japanese v1.011 GDI and your own English v1.2 DCP patch. Write a GDI to a separate folder, then select that new GDI here. Keep all tracks beside it. The Japanese native build is still in development.", Text);
        };
        build.Click += delegate { RunSetup(false); };
        play.Click += delegate { RunSetup(true); };
        buttons.Controls.AddRange(new Control[] { build, play, help, patch });
        layout.Controls.Add(buttons, 0, 2);
        layout.SetColumnSpan(buttons, 2);
        layout.RowStyles.Add(new RowStyle(SizeType.AutoSize));
        layout.RowStyles.Add(new RowStyle(SizeType.AutoSize));
        layout.RowStyles.Add(new RowStyle(SizeType.AutoSize));
        layout.RowStyles.Add(new RowStyle(SizeType.Percent, 100));
        layout.Controls.Add(log, 0, 3);
        layout.SetColumnSpan(log, 2);
        FormClosing += delegate(object sender, FormClosingEventArgs args) {
            if (task != null && !task.HasExited) {
                args.Cancel = true;
                MessageBox.Show(this, "Close the game launcher or let the current build finish.", Text);
            }
        };
    }

    private void RunSetup(bool launchOnly)
    {
        var script = Path.Combine(root, "scripts", "Setup-WindowsAlpha.ps1");
        if (!File.Exists(script)) {
            MessageBox.Show(this, "Place this setup executable beside the extracted port source.", Text);
            return;
        }
        var input = disc.Text.Trim();
        if ((!launchOnly || input.Length > 0) &&
            (!File.Exists(input) || !String.Equals(Path.GetExtension(input), ".gdi", StringComparison.OrdinalIgnoreCase))) {
            MessageBox.Show(this, "Choose an English-patched v1.2 GDI first.", Text);
            return;
        }
        // File paths are passed as arguments to a fixed local script. No shell
        // command is assembled from the selected disc path.
        var start = new ProcessStartInfo("powershell.exe",
            "-NoProfile -ExecutionPolicy Bypass -File \"" + script + "\" " +
            (launchOnly ? "-RunOnly" : "-BuildOnly") +
            (input.Length == 0 ? "" : " -Disc \"" + Path.GetFullPath(input) + "\"")) {
            WorkingDirectory = root, UseShellExecute = false, CreateNoWindow = true,
            RedirectStandardOutput = true, RedirectStandardError = true
        };
        log.Clear();
        build.Enabled = play.Enabled = false;
        var process = new Process { StartInfo = start, EnableRaisingEvents = true };
        task = process;
        process.OutputDataReceived += delegate(object sender, DataReceivedEventArgs args) { Append(args.Data); };
        process.ErrorDataReceived += delegate(object sender, DataReceivedEventArgs args) { Append(args.Data); };
        process.Exited += delegate {
            BeginInvoke((Action)delegate {
                log.AppendText("Finished with exit code " + process.ExitCode + Environment.NewLine);
                task = null;
                build.Enabled = play.Enabled = true;
                process.Dispose();
            });
        };
        try {
            process.Start();
            process.BeginOutputReadLine();
            process.BeginErrorReadLine();
        } catch (Exception error) {
            task = null;
            process.Dispose();
            build.Enabled = play.Enabled = true;
            log.AppendText(error.Message + Environment.NewLine);
        }
    }

    private void Append(string line)
    {
        if (line != null && !IsDisposed)
            BeginInvoke((Action)delegate { log.AppendText(line + Environment.NewLine); });
    }
}
