using System; using System.Windows; using System.Windows.Controls; using System.Windows.Threading;
class T { [STAThread] static void Main() {
  Console.WriteLine("CLR " + Environment.Version + " 64bit=" + Environment.Is64BitProcess);
  var w = new Window { Title = "WPF smoke test", Width = 320, Height = 160, Content = new TextBlock { Text = "WPF works" } };
  w.ContentRendered += (s, e) => { Console.WriteLine("RENDERED"); 
    var t = new DispatcherTimer { Interval = TimeSpan.FromSeconds(2) }; t.Tick += (a, b) => w.Close(); t.Start(); };
  new Application().Run(w); Console.WriteLine("CLOSED"); } }
