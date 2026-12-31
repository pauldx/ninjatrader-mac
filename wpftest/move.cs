// Test for scripts/move-together.cs: a stand-in for NinjaTrader with a "Control Center" and two charts on their
// own threads, dragged with synthetic mouse input. Ends with "MOVE PASS". Run only in a test prefix.
using System;
using System.Runtime.InteropServices;
using System.Threading;
using System.Windows;
using System.Windows.Interop;
using System.Windows.Media;
using System.Windows.Shell;
using System.Windows.Threading;

static class MoveTest
{
    [StructLayout(LayoutKind.Sequential)] struct Rect { public int L, T, R, B; }
    [DllImport("user32")] static extern bool GetWindowRect(IntPtr h, out Rect r);
    [DllImport("user32")] static extern bool SetCursorPos(int x, int y);
    [DllImport("user32")] static extern bool SetWindowPos(IntPtr h, IntPtr a, int x, int y, int w, int ht, uint f);
    [DllImport("user32")] static extern void mouse_event(uint f, int dx, int dy, uint d, UIntPtr e);
    [DllImport("user32")] static extern bool SetProcessDPIAware();
    [DllImport("user32")] static extern void keybd_event(byte key, byte scan, uint flags, UIntPtr e);

    static IntPtr Open(string title, int x, int y, int w, int h, bool chrome)
    {
        IntPtr hwnd = IntPtr.Zero;
        var ready = new ManualResetEvent(false);
        var t = new Thread(() =>
        {
            var win = new Window { Title = title, WindowStyle = WindowStyle.None, ResizeMode = ResizeMode.CanResize, Left = x, Top = y, Width = w, Height = h, Background = Brushes.SteelBlue, Topmost = true };
            if (chrome) WindowChrome.SetWindowChrome(win, new WindowChrome { CaptionHeight = 30 });
            else win.MouseLeftButtonDown += (s, e) => win.DragMove();
            if (title.StartsWith("Chart"))   // like NinjaTrader's charts: owned by a hidden window, but shown in the taskbar
                new WindowInteropHelper(win).Owner = new WindowInteropHelper(new Window { ShowInTaskbar = false }).EnsureHandle();
            win.Loaded += (s, e) => { hwnd = new WindowInteropHelper(win).Handle; ready.Set(); };
            win.Show();
            Dispatcher.Run();
        });
        t.SetApartmentState(ApartmentState.STA);
        t.IsBackground = true;
        t.Start();
        if (!ready.WaitOne(10000)) throw new Exception("no window: " + title);
        Thread.Sleep(1000);     // opening the next one at once can hang WPF here, with or without the helper
        return hwnd;
    }

    static void Drag(IntPtr h, int dx, int dy, bool bottomEdge = false)
    {
        Rect r;
        GetWindowRect(h, out r);
        int x = r.L + 60, y = bottomEdge ? r.B - 3 : r.T + 15;
        SetCursorPos(x, y); Thread.Sleep(150);
        mouse_event(2, 0, 0, 0, UIntPtr.Zero); Thread.Sleep(150);
        for (int i = 1; i <= 20; i++) { SetCursorPos(x + dx * i / 20, y + dy * i / 20); Thread.Sleep(15); }
        mouse_event(4, 0, 0, 0, UIntPtr.Zero); Thread.Sleep(900);
    }

    static bool ok = true;
    static void Check(string what, IntPtr[] w, Rect[] before, int[,] want, int taller = 0)
    {
        for (int i = 0; i < w.Length; i++)
        {
            Rect r;
            GetWindowRect(w[i], out r);
            int dx = r.L - before[i].L, dy = r.T - before[i].T;
            bool good = dx == want[i, 0] && dy == want[i, 1] && r.R - r.L == before[i].R - before[i].L
                && (r.B - r.T) - (before[i].B - before[i].T) == (i == 0 ? taller : 0);
            ok &= good;
            Console.WriteLine("{0} window {1}: moved {2},{3} want {4},{5} {6}", what, i, dx, dy, want[i, 0], want[i, 1], good ? "ok" : "FAIL");
            before[i] = r;
        }
    }

    static int Main(string[] args)
    {
        try { return Run(args); }
        catch (Exception e) { Console.WriteLine("MOVE FAIL " + e.Message); return 1; }
    }

    // "move.exe arrange": needs move-together.exe next to it, uses no mouse input. Ends with "ARRANGE PASS".
    static int Arrange()
    {
        for (int charts = 0; charts <= 5; charts += charts == 2 ? 3 : 1)
        {
            var w = new IntPtr[charts + 1];
            w[0] = Open("Control Center - Log", 300, 150, 900, 300, true);
            for (int i = 1; i <= charts; i++) w[i] = Open("Chart - " + i, 60 + 90 * i, 200 + 20 * i, 500, 400, true);
            Rect[] before = null;
            for (int pass = 1; pass <= 2; pass++)       // the second time nothing may change
            {
                var p = System.Diagnostics.Process.Start(new System.Diagnostics.ProcessStartInfo("move-together.exe", "--arrange move") { UseShellExecute = false });
                p.WaitForExit(); Thread.Sleep(800);
                var r = new Rect[w.Length];
                bool good = p.ExitCode == 0;
                for (int i = 0; i < w.Length; i++) { GetWindowRect(w[i], out r[i]); Console.WriteLine("  {0},{1} - {2},{3}", r[i].L, r[i].T, r[i].R, r[i].B); }
                for (int i = 0; i < w.Length; i++)
                {
                    good &= r[i].L >= r[0].L && r[i].R <= r[0].R && (i == 0 || r[i].T >= r[0].B);
                    for (int j = 0; j < i; j++) good &= r[i].L >= r[j].R || r[j].L >= r[i].R || r[i].T >= r[j].B || r[j].T >= r[i].B;
                }
                for (int i = 0; before != null && i < w.Length; i++) good &= r[i].Equals(before[i]);
                before = r;
                ok &= good;
                Console.WriteLine("arrange {0} charts, pass {1}: {2}", charts, pass, good ? "ok" : "FAIL");
            }
            foreach (var h in w) SetWindowPos(h, IntPtr.Zero, 0, 0, 0, 0, 0x97);
        }
        Console.WriteLine(ok ? "ARRANGE PASS" : "ARRANGE FAIL");
        return ok ? 0 : 1;
    }

    static int Run(string[] args)
    {
        SetProcessDPIAware();
        if (args.Length > 0 && args[0] == "arrange") return Arrange();
        int x = args.Length > 0 ? int.Parse(args[0]) : 1960;
        foreach (bool chrome in args.Length > 1 ? new[] { args[1] == "chrome" } : new[] { false, true })
        {
            string k = chrome ? "chrome" : "dragmove";
            var w = new[] { Open("Control Center - Log", x, 100, 400, 80, chrome), Open("Chart - A", x, 180, 200, 200, chrome), Open("Chart - B", x + 200, 180, 200, 200, chrome) };
            Thread.Sleep(2500);
            var b = new Rect[3];
            for (int i = 0; i < 3; i++) GetWindowRect(w[i], out b[i]);
            Drag(w[0], 90, 140); Check(k + " drag control center,", w, b, new[,] { { 90, 140 }, { 90, 140 }, { 90, 140 } });
            Drag(w[0], -60, -70); Check(k + " drag it back,", w, b, new[,] { { -60, -70 }, { -60, -70 }, { -60, -70 } });
            Drag(w[1], -20, 60); Check(k + " drag a chart,", w, b, new[,] { { -20, 60 }, { -20, 60 }, { -20, 60 } });
            Drag(w[2], 30, -20); Check(k + " drag the other chart,", w, b, new[,] { { 30, -20 }, { 30, -20 }, { 30, -20 } });
            keybd_event(0x10, 0, 0, UIntPtr.Zero); Drag(w[1], -15, 40); keybd_event(0x10, 0, 2, UIntPtr.Zero); Thread.Sleep(300);
            Check(k + " drag a chart with Shift,", w, b, new[,] { { 0, 0 }, { -15, 40 }, { 0, 0 } });
            Drag(w[0], 10, 10); Check(k + " drag control center again,", w, b, new[,] { { 10, 10 }, { 10, 10 }, { 10, 10 } });
            if (chrome)     // the plain style has no edge to grab here
            {
                Drag(w[0], 0, 70, true); Check(k + " make control center taller,", w, b, new[,] { { 0, 0 }, { 0, 70 }, { 0, 70 } }, 70);
                Drag(w[0], 0, -40, true); Check(k + " make it shorter,", w, b, new[,] { { 0, 0 }, { 0, -40 }, { 0, -40 } }, -40);
            }
            for (int i = 1; i <= 10; i++) { SetWindowPos(w[0], IntPtr.Zero, 0, 0, b[0].R - b[0].L, b[0].B - b[0].T + 5 * i, 0x16); Thread.Sleep(20); }
            Thread.Sleep(600); Check(k + " resized by macOS,", w, b, new[,] { { 0, 0 }, { 0, 50 }, { 0, 50 } }, 50);
            SetWindowPos(w[0], IntPtr.Zero, b[0].L + 25, b[0].T + 5, 0, 0, 0x15); Thread.Sleep(600);
            Check(k + " moved by the program,", w, b, new[,] { { 25, 5 }, { 0, 0 }, { 0, 0 } });
            foreach (var h in w) SetWindowPos(h, IntPtr.Zero, 0, 0, 0, 0, 0x97);
        }
        Console.WriteLine(ok ? "MOVE PASS" : "MOVE FAIL");
        return ok ? 0 : 1;
    }
}
