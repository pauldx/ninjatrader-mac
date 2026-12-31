using System; using System.Net; using System.Security; using System.Security.Cryptography; using System.Text; using System.Management; using Microsoft.Win32; using System.Runtime.InteropServices;
class S { static void T(string n, Func<string> f){ try { Console.WriteLine(n+": "+f()); } catch(Exception e){ Console.WriteLine(n+": FAIL "+e.GetType().Name+" "+e.Message);} }
 static void Main(){
  T("SecureString", ()=>{ var s=new SecureString(); foreach(var c in "sample text") s.AppendChar(c); s.MakeReadOnly(); return (new NetworkCredential("",s).Password=="sample text").ToString(); });
  T("SecureString copy", ()=>{ var s=new SecureString(); foreach(var c in "sample text") s.AppendChar(c); var d=s.Copy(); s.Dispose(); return (new NetworkCredential("",d).Password=="sample text").ToString(); });
  foreach(MemoryProtectionScope sc in Enum.GetValues(typeof(MemoryProtectionScope))) T("ProtectedMemory "+sc, ()=>{ var b=Encoding.ASCII.GetBytes("0123456789abcdef"); ProtectedMemory.Protect(b,sc); bool ch=Encoding.ASCII.GetString(b)!="0123456789abcdef"; ProtectedMemory.Unprotect(b,sc); return "roundtrip="+(Encoding.ASCII.GetString(b)=="0123456789abcdef")+" encrypted="+ch; });
  foreach(DataProtectionScope sc in Enum.GetValues(typeof(DataProtectionScope))) T("DPAPI entropy "+sc, ()=>{ var b=Encoding.UTF8.GetBytes("test"); var e=new byte[]{9,8,7}; return (Encoding.UTF8.GetString(ProtectedData.Unprotect(ProtectedData.Protect(b,e,sc),e,sc))=="test").ToString(); });
  T("AES", ()=>{ using(var a=Aes.Create()){ var x=a.CreateEncryptor().TransformFinalBlock(new byte[33],0,33); return (a.CreateDecryptor().TransformFinalBlock(x,0,x.Length).Length==33).ToString(); }});
  T("RSA 2048", ()=>{ using(var r=new RSACryptoServiceProvider(2048)){ var x=r.Encrypt(new byte[5],true); return (r.Decrypt(x,true).Length==5).ToString(); }});
  T("PBKDF2", ()=>new Rfc2898DeriveBytes("p",new byte[8],1000).GetBytes(16).Length.ToString());
  T("HMACSHA256", ()=>BitConverter.ToString(new HMACSHA256(new byte[4]).ComputeHash(new byte[1])).Substring(0,11));
  foreach(var root in new[]{Registry.LocalMachine}) T("reg names", ()=>{ using(var k=root.OpenSubKey(@"HARDWARE\DESCRIPTION\System\CentralProcessor\0")) return string.Join(",",k.GetValueNames()); });
  T("reg GetValue", ()=>""+Registry.GetValue(@"HKEY_LOCAL_MACHINE\HARDWARE\DESCRIPTION\System\CentralProcessor\0","ProcessorNameString",null));
  foreach(var q in new[]{"Win32_Processor:Name,ProcessorId,Manufacturer,UniqueId","Win32_BaseBoard:SerialNumber,Manufacturer,Product","Win32_BIOS:SerialNumber,Manufacturer","Win32_ComputerSystemProduct:UUID","Win32_OperatingSystem:SerialNumber,Caption"}) foreach(var p in q.Split(':')[1].Split(',')) T(q.Split(':')[0]+"."+p, ()=>{ foreach(ManagementObject o in new ManagementObjectSearcher("select * from "+q.Split(':')[0]).Get()){ var v=o[p]; return v==null?"NULL":(v.ToString().Length==0?"EMPTY":"set"); } return "no rows"; });
 } }
