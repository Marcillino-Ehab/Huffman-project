using System;
using System.Diagnostics;
using System.Drawing;
using System.IO;
using System.Text;
using System.Text.RegularExpressions;
using System.Windows.Forms;

public class CompressorForm : Form
{
    // the C++ program must be in the same folder as the GUI
    private readonly string backend =
        Path.Combine(AppDomain.CurrentDomain.BaseDirectory, "Application.exe");

    private TextBox pathBox = new TextBox();
    private DataGridView sizeGrid = new DataGridView();
    private DataGridView codeGrid = new DataGridView();
    private TextBox logBox = new TextBox();
    private Label status = new Label();

    private string lastInput = "";     // last file that was compressed
    private string lastFinal = "";     // its final .com file

    public CompressorForm()
    {
        Text = "Huffman Compressor";
        ClientSize = new Size(760, 600);
        MinimumSize = new Size(600, 450);
        StartPosition = FormStartPosition.CenterScreen;

        // toolbar: the three buttons
        FlowLayoutPanel bar = new FlowLayoutPanel();
        bar.Dock = DockStyle.Top;
        bar.Height = 56;
        bar.Padding = new Padding(6);
        bar.Controls.Add(MakeButton("Browse...", delegate { Browse(); }));
        bar.Controls.Add(MakeButton("Compress", delegate { CompressFile(); }));
        bar.Controls.Add(MakeButton("Decompress", delegate { DecompressFile(); }));

        pathBox.Dock = DockStyle.Top;
        pathBox.ReadOnly = true;

        SetupGrid(sizeGrid, "File", "Size before (bytes)", "Size after (bytes)",
                  "Code tables (bytes)", "Rounds");
        sizeGrid.Dock = DockStyle.Top;
        sizeGrid.Height = 70;

        SetupGrid(codeGrid, "Byte", "Character", "Frequency", "Huffman code", "Bits");
        codeGrid.Dock = DockStyle.Fill;

        logBox.Dock = DockStyle.Bottom;
        logBox.Height = 130;
        logBox.Multiline = true;
        logBox.ReadOnly = true;
        logBox.ScrollBars = ScrollBars.Vertical;

        status.Dock = DockStyle.Bottom;
        status.Height = 22;
        status.BorderStyle = BorderStyle.Fixed3D;
        status.Text = "Choose a file to start.";

        // the Fill control is added first so the docked ones get their space
        Controls.Add(codeGrid);
        Controls.Add(sizeGrid);
        Controls.Add(pathBox);
        Controls.Add(bar);
        Controls.Add(logBox);
        Controls.Add(status);
    }

    private Button MakeButton(string text, EventHandler onClick)
    {
        Button b = new Button();
        b.Text = text;
        b.Size = new Size(110, 40);
        b.Click += onClick;
        return b;
    }

    private void SetupGrid(DataGridView grid, params string[] headers)
    {
        grid.ReadOnly = true;
        grid.AllowUserToAddRows = false;
        grid.RowHeadersVisible = false;
        grid.BackgroundColor = Color.White;
        grid.AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode.Fill;
        grid.SelectionMode = DataGridViewSelectionMode.FullRowSelect;

        foreach (string h in headers)
            grid.Columns.Add(h, h);
    }

    private void Browse()
    {
        using (OpenFileDialog dialog = new OpenFileDialog())
        {
            dialog.Filter =
                "Text files (*.txt)|*.txt|Compressed files (*.com)|*.com|All files (*.*)|*.*";

            if (dialog.ShowDialog(this) != DialogResult.OK)
                return;

            pathBox.Text = dialog.FileName;
            sizeGrid.Rows.Clear();
            codeGrid.Rows.Clear();
            logBox.Clear();
            status.Text = "File selected.";
        }
    }

    // runs: Application.exe <option> "<file>"   and returns the exit code
    // runs: Application.exe <option> "<file>" [rounds]   and returns the exit code
    private int RunBackend(string option, string file, out string output, int rounds = 0)
    {
        output = "";

        if (!File.Exists(backend))
        {
            MessageBox.Show(this, "Application.exe was not found next to the GUI.");
            return -1;
        }

        ProcessStartInfo info = new ProcessStartInfo();
        info.FileName = backend;
        info.Arguments = option + " \"" + file + "\"" + (rounds > 0 ? " " + rounds : "");
        info.UseShellExecute = false;
        info.CreateNoWindow = true;
        info.RedirectStandardOutput = true;
        info.RedirectStandardError = true;

        StringBuilder text = new StringBuilder();
        DataReceivedEventHandler collect = delegate (object s, DataReceivedEventArgs e)
        {
            if (e.Data != null)
                lock (text) { text.AppendLine(e.Data); }
        };

        Cursor = Cursors.WaitCursor;
        try
        {
            using (Process p = new Process())
            {
                p.StartInfo = info;
                p.OutputDataReceived += collect;
                p.ErrorDataReceived += collect;
                p.Start();
                p.BeginOutputReadLine();
                p.BeginErrorReadLine();
                p.WaitForExit();

                output = text.ToString();
                logBox.Text = logBox.Text + output;     // keep the messages of all rounds
                return p.ExitCode;
            }
        }
        finally
        {
            Cursor = Cursors.Default;
        }
    }

    private void CompressFile()
    {
        string input = pathBox.Text;

        if (!File.Exists(input))
        {
            MessageBox.Show(this, "Please choose a file first.");
            return;
        }

        sizeGrid.Rows.Clear();
        codeGrid.Rows.Clear();
        logBox.Clear();

        string current = input;
        int rounds = 0;
        long tables = 0;

        while (rounds < 5)
        {
            string output;
            int exit = RunBackend("-c", current, out output, 1);   // ONE round only

            // exit != 0 or no .com produced: no further benefit (or an error)
            if (exit != 0 || !File.Exists(current + ".com"))
                break;

            tables += new FileInfo(current + ".cod").Length;
            current += ".com";
            rounds++;

            if (rounds < 5 &&
                MessageBox.Show(this, "Round " + rounds + " finished.\nCompress again?",
                                "Continue?", MessageBoxButtons.YesNo) != DialogResult.Yes)
                break;
        }

        if (rounds == 0)
        {
            status.Text = "Nothing was compressed. See the messages below.";
            return;
        }

        // the C++ wrote a .meta containing "1" for each round; store the real count
        File.WriteAllText(current + ".meta", rounds.ToString());

        lastInput = input;
        lastFinal = current;

        sizeGrid.Rows.Add(Path.GetFileName(input), new FileInfo(input).Length,
                          new FileInfo(current).Length, tables, rounds);
        ShowCodes(input);
        status.Text = "Compressed to " + Path.GetFileName(current) + " (" + rounds + " round(s))";
    }

    // frequencies of the original file + the codes of round 1 from its .cod file
    private void ShowCodes(string input)
    {
        int[] freq = new int[256];
        foreach (byte b in File.ReadAllBytes(input))
            freq[b]++;

        string[] lines = File.ReadAllLines(input + ".cod");
        int count = int.Parse(lines[1]);

        for (int i = 0; i < count; i++)
        {
            string[] parts = lines[2 + i].Split(' ');
            int value = int.Parse(parts[0]);
            codeGrid.Rows.Add(value, CharName(value), freq[value], parts[1], parts[1].Length);
        }
    }

    private string CharName(int c)
    {
        if (c == '\n') return "\\n (newline)";
        if (c == '\r') return "\\r (return)";
        if (c == '\t') return "\\t (tab)";
        if (c == ' ') return "space";
        if (c > 32 && c <= 126) return ((char)c).ToString();
        return "(non-printable)";
    }

    private void DecompressFile()
    {
        string file = pathBox.Text;

        // right after compressing, use the final file automatically
        if (file == lastInput && lastFinal != "")
            file = lastFinal;

        int rounds;
        if (!File.Exists(file) || !File.Exists(file + ".meta") ||
            !int.TryParse(File.ReadAllText(file + ".meta").Trim(), out rounds))
        {
            MessageBox.Show(this, "Choose the final .com file (the one that has a .meta file).");
            return;
        }

        string original = file;
        for (int r = 0; r < rounds && original.EndsWith(".com"); r++)
            original = original.Substring(0, original.Length - 4);

        if (File.Exists(original) &&
            MessageBox.Show(this, Path.GetFileName(original) + " already exists. Overwrite it?",
                            "Confirm", MessageBoxButtons.YesNo) != DialogResult.Yes)
            return;

        string output;
        int exit = RunBackend("-d", file, out output);

        if (exit != 0)
        {
            status.Text = "Decompression failed. See the messages below.";
            return;
        }

        sizeGrid.Rows.Clear();
        sizeGrid.Rows.Add(Path.GetFileName(original), new FileInfo(file).Length,
                          new FileInfo(original).Length, "-", rounds);
        status.Text = "Restored " + Path.GetFileName(original);
    }

    [STAThread]
    public static void Main()
    {
        Application.Run(new CompressorForm());
    }
}
