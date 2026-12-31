var u=["https://example.com/","https://expired.badssl.com/"];
for (var i=0;i<u.length;i++){ try { var r=new ActiveXObject("WinHttp.WinHttpRequest.5.1"); r.SetTimeouts(10000,10000,10000,10000); r.Open("GET",u[i],false); r.Send(); WScript.Echo(u[i]+" "+r.Status);} catch(e){ WScript.Echo(u[i]+" FAIL "+(e.number>>>0).toString(16)+" "+e.message);} }
