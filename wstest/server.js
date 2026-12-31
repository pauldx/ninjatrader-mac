// Strict RFC 6455 test server, no libraries. Plain on 18080, TLS on 18443. Local only.
const net=require('net'),tls=require('tls'),fs=require('fs'),crypto=require('crypto');
function frame(op,fin,p){p=Buffer.from(p);let h;if(p.length<126)h=Buffer.from([(fin?128:0)|op,p.length]);else if(p.length<65536){h=Buffer.alloc(4);h[0]=(fin?128:0)|op;h[1]=126;h.writeUInt16BE(p.length,2)}else{h=Buffer.alloc(10);h[0]=(fin?128:0)|op;h[1]=127;h.writeBigUInt64BE(BigInt(p.length),2)}return Buffer.concat([h,p])}
const sleep=ms=>new Promise(r=>setTimeout(r,ms));
function conn(s){let buf=Buffer.alloc(0),open=false,path='',msg=[],mop=0,pongs=[],masks=new Set(),frames=0;s.setNoDelay(true);s.on('error',()=>{});
 const bad=m=>{console.log('SERVER FAIL '+path+': '+m);s.destroy()};
 s.on('data',d=>{buf=Buffer.concat([buf,d]);
  if(!open){const i=buf.indexOf('\r\n\r\n');if(i<0)return;const h=buf.slice(0,i).toString();buf=buf.slice(i+4);path=h.split(' ')[1];const k=/sec-websocket-key: *(\S+)/i.exec(h),v=/sec-websocket-version: *(\S+)/i.exec(h);
   if(!k||Buffer.from(k[1],'base64').length!==16||!v||v[1]!=='13')return bad('handshake');
   s.write('HTTP/1.1 101 Switching Protocols\r\nUpgrade: websocket\r\nConnection: Upgrade\r\nSec-WebSocket-Accept: '+crypto.createHash('sha1').update(k[1]+'258EAFA5-E914-47DA-95CA-C5AB0DC85B11').digest('base64')+'\r\n\r\n');open=true;start()}
  for(;;){if(buf.length<2)return;const fin=buf[0]>>7,op=buf[0]&15;if(buf[0]&0x70)return bad('rsv');if(!(buf[1]&128))return bad('unmasked');let n=buf[1]&127,o=2;if(n===126){if(buf.length<4)return;n=buf.readUInt16BE(2);if(n<126)return bad('length form');o=4}else if(n===127){if(buf.length<10)return;n=Number(buf.readBigUInt64BE(2));if(n<65536)return bad('length form');o=10}
   if(buf.length<o+4+n)return;const m=buf.slice(o,o+4);const p=Buffer.from(buf.slice(o+4,o+4+n));for(let i=0;i<n;i++)p[i]^=m[i&3];buf=buf.slice(o+4+n);frames++;masks.add(m.toString('hex'));on(op,fin,p)}});
 function on(op,fin,p){if(op>=8&&(!fin||p.length>125))return bad('control frame');
  if(op===10){pongs.push(p.toString());return}
  if(op===9){s.write(frame(10,1,p));return}
  if(op===8){const c=p.length>=2?p.readUInt16BE(0):1005;console.log(`server: ${path} close ${c} "${p.slice(2)}" frames ${frames} masks ${masks.size}`);if(frames>20&&masks.size<frames*0.9)bad('masks repeat');s.end(frame(8,1,p));return}
  if(op===0){if(!mop)return bad('stray continuation')}else{if(mop)return bad('new message inside message');if(op!==1&&op!==2)return bad('opcode');mop=op}
  msg.push(p);if(fin){const all=Buffer.concat(msg),o=mop;msg=[];mop=0;if(path==='/pongs')s.write(frame(1,1,JSON.stringify(pongs)));else s.write(frame(o,1,all))}}
 async function start(){
  if(path==='/frag'){const t=Buffer.from('héllo wörld 😀 '.repeat(3000));let out=[],i=0,first=true;while(i<t.length){const n=Math.min(1+Math.floor(Math.random()*9000),t.length-i);out.push(frame(first?1:0,i+n>=t.length,t.slice(i,i+n)));first=false;i+=n;if(i<t.length)out.push(frame(9,1,'ping'+out.length))}const all=Buffer.concat(out);i=0;while(i<all.length){const n=1+Math.floor(Math.random()*(i<200?1:3000));s.write(all.slice(i,i+n));i+=n;if(Math.random()<.5)await sleep(1)}
   await sleep(300);const want=out.length>>1;s.write(frame(1,1,`pongs ${pongs.length}/${want} ${pongs.every(x=>x.startsWith('ping'))}`))}
  if(path==='/burst'){for(let i=0;i<20000;i++)s.write(frame(1,1,'{"e":"md","i":'+i+'}'))}
  if(path==='/close'){s.write(frame(1,1,'bye'));s.write(frame(8,1,Buffer.concat([Buffer.from([0x03,0xe9]),Buffer.from('going away')])))}
  if(path==='/drop'){s.write(frame(1,1,'x'));await sleep(100);s.destroy()}
  if(path==='/badutf8')s.write(frame(1,1,Buffer.from([0x61,0xff,0x62])));
  if(path==='/masked')s.write(Buffer.from([0x81,0x81,1,2,3,4,0x60]));
  if(path==='/keep'){await sleep(3500);s.write(frame(1,1,'unsolicited '+pongs.length))}
 }}
net.createServer(conn).listen(18080,'127.0.0.1');
tls.createServer({key:fs.readFileSync('key.pem'),cert:fs.readFileSync('cert.pem')},conn).listen(18443,'127.0.0.1',()=>console.log('server ready'));
setTimeout(()=>process.exit(0),+process.argv[2]||90000);
