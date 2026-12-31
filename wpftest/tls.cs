using System; using System.Net;
class T { static void Main() { ServicePointManager.SecurityProtocol = SecurityProtocolType.Tls12;
 foreach (var u in new[]{"https://www.winehq.org/","https://expired.badssl.com/"}) try { var r=(HttpWebRequest)WebRequest.Create(u); r.Timeout=15000; r.Method="HEAD"; using(var x=(HttpWebResponse)r.GetResponse()) Console.WriteLine(u+" "+(int)x.StatusCode); } catch(Exception e){ Console.WriteLine(u+" FAIL "+e.Message); } } }
