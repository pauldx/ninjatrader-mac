// NinjaTrader's top bar ("Control Center"), charts and other windows are separate. This keeps them together: while the
// user drags one of them, the others move by the same distance; with Shift held down, only that one moves. While the
// Control Center is resized, the others follow its bottom edge.
// It runs next to NinjaTrader, does not change it, and ends with it. The launcher compiles and starts it.
using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Runtime.InteropServices;
using System.Text;
using System.Threading;

static class MoveTogether
{
    const string Title = "Control Center";
    const uint LocationChange = 0x800B;
    // no size, no z-order, no activate, no owner z-order, async: a busy chart must not hold up the drag
    const uint MoveOnly = 0x1 | 0x4 | 0x10 | 0x200 | 0x4000;

    [StructLayout(LayoutKind.Sequential)] struct Rect { public int L, T, R, B; }
    [StructLayout(LayoutKind.Sequential)] struct Msg { public IntPtr Hwnd; public uint Id; public IntPtr W, L; public uint Time; public int X, Y; }
    [StructLayout(LayoutKind.Sequential)] struct GuiInfo { public int Size, Flags; public IntPtr Active, Focus, Capture, Menu, MoveSize, Caret; public Rect R; }
    [StructLayout(LayoutKind.Sequential)] struct MonitorInfo { public int Size; public Rect Full, Work; public uint Flags; }
    delegate void EventProc(IntPtr hook, uint ev, IntPtr hwnd, int obj, int child, uint thread, uint time);
    delegate bool EnumProc(IntPtr hwnd, IntPtr l);

    [DllImport("user32")] static extern IntPtr SetWinEventHook(uint min, uint max, IntPtr mod, EventProc p, uint pid, uint tid, uint flags);
    [DllImport("user32")] static extern bool EnumWindows(EnumProc p, IntPtr l);
    [DllImport("user32")] static extern bool GetWindowRect(IntPtr h, out Rect r);
    [DllImport("user32")] static extern bool IsWindowVisible(IntPtr h);
    [DllImport("user32")] static extern bool IsIconic(IntPtr h);
    [DllImport("user32")] static extern bool IsZoomed(IntPtr h);
    [DllImport("user32")] static extern IntPtr GetWindow(IntPtr h, uint cmd);
    [DllImport("user32")] static extern int GetWindowLong(IntPtr h, int index);
    [DllImport("user32", CharSet = CharSet.Unicode)] static extern int GetWindowText(IntPtr h, StringBuilder s, int n);
    [DllImport("user32")] static extern uint GetWindowThreadProcessId(IntPtr h, out uint pid);
    [DllImport("user32")] static extern bool GetGUIThreadInfo(uint tid, ref GuiInfo i);
    [DllImport("user32")] static extern bool SetWindowPos(IntPtr h, IntPtr after, int x, int y, int w, int ht, uint flags);
    [DllImport("user32")] static extern uint MsgWaitForMultipleObjects(uint n, IntPtr[] h, bool all, uint ms, uint mask);
    [DllImport("user32")] static extern bool PeekMessage(out Msg m, IntPtr h, uint min, uint max, uint remove);
    [DllImport("user32")] static extern IntPtr DispatchMessage(ref Msg m);
    [DllImport("user32")] static extern bool SetProcessDPIAware();
    [DllImport("user32")] static extern short GetAsyncKeyState(int key);
    [DllImport("user32")] static extern IntPtr MonitorFromWindow(IntPtr h, uint flags);
    [DllImport("user32")] static extern bool GetMonitorInfo(IntPtr monitor, ref MonitorInfo i);
    [DllImport("user32")] static extern bool PostMessage(IntPtr h, uint m, IntPtr w, IntPtr l);

    static uint pid;
    static EventProc proc;      // kept here so that it is not garbage collected while Wine still calls it
    static IntPtr dragged;      // the window the user is moving, or zero
    static bool alone;          // Shift was down when the drag began
    static int lastSeen;        // when the drag was last seen; Escape puts the window back just after it ends
    static Rect start;          // where the dragged window was when the drag began
    static readonly Dictionary<IntPtr, Rect> known = new Dictionary<IntPtr, Rect>();    // last known place of each window
    static readonly Dictionary<IntPtr, Rect> others = new Dictionary<IntPtr, Rect>();   // where the others were at the start

    static bool IsCenter(IntPtr h)
    {
        var s = new StringBuilder(64);
        GetWindowText(h, s, s.Capacity);
        return s.ToString().StartsWith(Title, StringComparison.Ordinal) && IsMain(h);
    }

    // Charts are owned by a hidden drawing window, so an owner alone does not mean "dialog": windows that show in the
    // taskbar (WS_EX_APPWINDOW) count too. NinjaTrader itself keeps the drawing window on its chart.
    static bool IsMain(IntPtr h)
    {
        return GetWindow(h, 4) == IntPtr.Zero || (GetWindowLong(h, -20) & 0x40000) != 0;
    }

    static List<IntPtr> TopWindows()
    {
        var list = new List<IntPtr>();
        EnumWindows((h, l) =>
        {
            uint p;
            GetWindowThreadProcessId(h, out p);
            // Dialogs and menus are left alone; minimized and maximized ones have no place to shift.
            if (p == pid && IsWindowVisible(h) && !IsIconic(h) && !IsZoomed(h) && IsMain(h)) list.Add(h);
            return true;
        }, IntPtr.Zero);
        return list;
    }

    static bool UserIsMoving(IntPtr h)
    {
        uint p;
        var i = new GuiInfo { Size = Marshal.SizeOf(typeof(GuiInfo)) };
        return GetGUIThreadInfo(GetWindowThreadProcessId(h, out p), ref i) && (i.Flags & 2) != 0 && i.MoveSize == h;   // GUI_INMOVESIZE
    }

    static bool SameSize(Rect a, Rect b) { return a.R - a.L == b.R - b.L && a.B - a.T == b.B - b.T; }

    static void OnMove(IntPtr hook, uint ev, IntPtr hwnd, int obj, int child, uint thread, uint time)
    {
        Rect now, last;
        if (obj != 0 || hwnd == IntPtr.Zero || !IsWindowVisible(hwnd) || !IsMain(hwnd) || !GetWindowRect(hwnd, out now)) return;
        // Keep the known place while minimized or maximized, so that coming back does not look like a move or resize.
        if (IsIconic(hwnd) || IsZoomed(hwnd)) { if (hwnd == dragged) dragged = IntPtr.Zero; return; }
        if (!known.TryGetValue(hwnd, out last)) last = now;
        known[hwnd] = now;
        if (dragged != IntPtr.Zero && hwnd != dragged) return;      // moved by us

        // macOS can resize a window by itself, without Wine's "user is moving" flag: only the bottom edge changes.
        bool center = IsCenter(hwnd), resized = center && now.T == last.T && now.B != last.B;
        if (resized) lastSeen = Environment.TickCount;
        if (dragged == IntPtr.Zero)
        {
            if (!resized && !(UserIsMoving(hwnd) && (center || SameSize(now, last)))) return;
            dragged = hwnd;
            alone = !resized && GetAsyncKeyState(0x10) < 0;
            lastSeen = Environment.TickCount;
            start = last;
            others.Clear();
            foreach (var h in TopWindows()) { Rect r; if (h != hwnd && GetWindowRect(h, out r)) others[h] = r; }
        }
        if (alone || (!center && !SameSize(now, start))) return;
        // The bottom edge gives the right distance both for a move and for a resize. Sideways, only a move counts.
        int dx = now.R - now.L == start.R - start.L ? now.L - start.L : 0, dy = now.B - start.B;
        foreach (var o in others)
            SetWindowPos(o.Key, IntPtr.Zero, o.Value.L + dx, o.Value.T + dy, 0, 0, MoveOnly);
    }

    static Process Find(string name, int seconds)
    {
        for (int i = 0; i <= seconds; i++, Thread.Sleep(1000))
        {
            var p = Process.GetProcessesByName(name);
            if (p.Length > 0) return p[0];
        }
        return null;
    }

    // Used by relaunch.sh: ask NinjaTrader to close, as its own close button does. It may show a question first.
    static void Close()
    {
        var app = Find("NinjaTrader", 0);
        if (app == null) return;
        pid = (uint)app.Id;
        foreach (var h in TopWindows()) if (IsCenter(h)) { PostMessage(h, 0x10, IntPtr.Zero, IntPtr.Zero); Console.WriteLine("asked to close"); return; }
        Console.WriteLine("Control Center not found");
    }

    static void Place(IntPtr h, int x, int y, int w, int ht) { SetWindowPos(h, IntPtr.Zero, x, y, w, ht, MoveOnly & ~1u); }

    // Used by arrange.sh: Control Center across the top of its screen, the other open windows side by side below it
    // (in more rows from the fifth on), in their present order from left to right. Minimized and maximized ones stay as they are.
    static int Arrange(string name)
    {
        SetProcessDPIAware();
        var app = Find(name, 0);
        if (app == null) { Console.WriteLine("NinjaTrader is not running"); return 1; }
        pid = (uint)app.Id;
        var center = IntPtr.Zero;
        var rest = new List<KeyValuePair<Rect, IntPtr>>();
        Rect r;
        foreach (var h in TopWindows())
        {
            if (!GetWindowRect(h, out r) || r.R <= r.L || r.B <= r.T) continue;
            if (IsCenter(h)) center = h; else rest.Add(new KeyValuePair<Rect, IntPtr>(r, h));
        }
        if (center == IntPtr.Zero) { Console.WriteLine("Control Center not found, or it is minimized or maximized"); return 1; }
        // With several rows, top to bottom comes first, so that arranging again changes nothing.
        rest.Sort((a, b) => rest.Count > 4 && a.Key.T != b.Key.T ? a.Key.T.CompareTo(b.Key.T) : a.Key.L.CompareTo(b.Key.L));
        var m = new MonitorInfo { Size = Marshal.SizeOf(typeof(MonitorInfo)) };
        if (!GetMonitorInfo(MonitorFromWindow(center, 2), ref m)) { Console.WriteLine("screen size not found"); return 1; }
        Rect a0 = m.Work;
        int width = a0.R - a0.L, height = a0.B - a0.T;
        Place(center, a0.L, a0.T, width, height * 28 / 100);
        // The running helper may take this for a resize by the user and shift the others: wait until it has finished.
        Thread.Sleep(1000);
        GetWindowRect(center, out r);
        int top = r.B, rows = (rest.Count + 3) / 4, done = 0;
        for (int row = 0; row < rows; row++)
        {
            int n = (rest.Count - done + rows - row - 1) / (rows - row);
            int y = top + (a0.B - top) * row / rows, y2 = top + (a0.B - top) * (row + 1) / rows;
            for (int i = 0; i < n; i++, done++)
            {
                int x = a0.L + width * i / n;
                Place(rest[done].Value, x, y, a0.L + width * (i + 1) / n - x, y2 - y);
            }
        }
        Console.WriteLine("arranged " + (rest.Count + 1) + " windows");
        return 0;
    }

    static void Main(string[] args)
    {
        if (args.Length > 0 && args[0] == "--arrange") { Environment.ExitCode = Arrange(args.Length > 1 ? args[1] : "NinjaTrader"); return; }
        if (args.Length > 0 && args[0] == "--close") { Close(); return; }
        bool first;
        using (new Mutex(true, "ninjatrader-mac-move-together", out first))
        {
            if (!first) return;
            SetProcessDPIAware();
            var app = Find(args.Length > 0 ? args[0] : "NinjaTrader", 120);
            if (app == null) return;
            pid = (uint)app.Id;
            proc = OnMove;
            SetWinEventHook(LocationChange, LocationChange, IntPtr.Zero, proc, pid, 0, 0);
            var wait = new[] { app.Handle };
            while (true)
            {
                foreach (var h in TopWindows()) { Rect k; if (!known.ContainsKey(h) && GetWindowRect(h, out k)) known[h] = k; }
                uint r = MsgWaitForMultipleObjects(1, wait, false, dragged != IntPtr.Zero ? 100u : 1000u, 0x4FF);
                if (r == 0) return;     // NinjaTrader has ended
                Msg m;
                while (PeekMessage(out m, IntPtr.Zero, 0, 0, 1)) DispatchMessage(ref m);
                if (dragged == IntPtr.Zero) continue;
                if (UserIsMoving(dragged)) lastSeen = Environment.TickCount;
                else if (Environment.TickCount - lastSeen > 300) dragged = IntPtr.Zero;
            }
        }
    }
}
