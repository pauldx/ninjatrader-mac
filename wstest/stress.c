/* client <-> server through websocket.dll only; random buffer sizes, network splits, pings */
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
typedef union { struct { BYTE*p; ULONG n; } d; struct { BYTE*p; ULONG n; USHORT s; } c; } BUF;
typedef struct { char*n; ULONG nl; char*v; ULONG vl; } HDR;
typedef struct { int t; void*v; ULONG s; } PROP;
#define F(r,n,a) typedef r (WINAPI*t##n)a; static t##n n;
F(HRESULT,WebSocketCreateClientHandle,(PROP*,ULONG,void**)) F(HRESULT,WebSocketCreateServerHandle,(PROP*,ULONG,void**))
F(HRESULT,WebSocketBeginClientHandshake,(void*,void*,ULONG,void*,ULONG,HDR*,ULONG,HDR**,ULONG*))
F(HRESULT,WebSocketEndClientHandshake,(void*,HDR*,ULONG,ULONG*,ULONG*,ULONG*))
F(HRESULT,WebSocketBeginServerHandshake,(void*,char*,void*,ULONG,HDR*,ULONG,HDR**,ULONG*)) F(HRESULT,WebSocketEndServerHandshake,(void*))
F(HRESULT,WebSocketSend,(void*,ULONG,BUF*,void*)) F(HRESULT,WebSocketReceive,(void*,BUF*,void*))
F(HRESULT,WebSocketGetAction,(void*,ULONG,BUF*,ULONG*,int*,ULONG*,void**,void**)) F(void,WebSocketCompleteAction,(void*,void*,ULONG))
F(void,WebSocketAbortHandle,(void*)) F(void,WebSocketDeleteHandle,(void*))
#define DIE(...) do { printf("FAIL line %d: ",__LINE__); printf(__VA_ARGS__); puts(""); exit(1);} while(0)
#define HR(x) do { HRESULT h_=(x); if (h_<0) DIE("%s = %#lx",#x,h_);} while(0)
struct side { void*h; BYTE*mem; ULONG memsize, rs, ss; BYTE*pipe; ULONG pn, pcap; BYTE*msg; ULONG mn; ULONG sent, got, pings, lastt; int closed; };
static void inb(struct side*s,BYTE*p,ULONG n,BYTE*app,ULONG appn){ if(!n)return; if(p>=s->mem&&p+n<=s->mem+s->memsize)return; if(app&&p>=app&&p+n<=app+appn)return; DIE("pointer outside buffer"); }
static void push(struct side*to,BYTE*p,ULONG n){ if(to->pn+n>to->pcap){to->pcap=(to->pn+n)*2;to->pipe=realloc(to->pipe,to->pcap);} memcpy(to->pipe+to->pn,p,n); to->pn+=n; }
static int sendq(struct side*s,struct side*o,BYTE*app,ULONG appn){ BUF b[2]; ULONG c=2,t,i,tot=0; int a; void*x,*ctx; memset(b,0,sizeof b);
  HR(WebSocketGetAction(s->h,1,b,&c,&a,&t,&x,&ctx)); if(!a) return 0;
  if(a==1){ for(i=0;i<c;i++){ inb(s,b[i].d.p,b[i].d.n,app,appn); if(!(app&&b[i].d.p>=app&&b[i].d.p<app+appn)&&b[i].d.n>(s->rs>s->ss?s->rs:s->ss)&&t!=0x80000004) DIE("buffer too long %lu",b[i].d.n); push(o,b[i].d.p,b[i].d.n); tot+=b[i].d.n; } WebSocketCompleteAction(s->h,ctx,tot); return 1; }
  if(a!=2) DIE("send action %d",a); if(x!=(void*)0x1234) DIE("ctx"); WebSocketCompleteAction(s->h,ctx,0); return 2; }
/* returns 1 when one receive finished, 0 when out of data */
static int recvq(struct side*s,struct side*o,ULONG*type,USHORT*status){ for(;;){ BUF b[1]; ULONG c=1,t,n; int a; void*x,*ctx; memset(b,0,sizeof b);
  HR(WebSocketGetAction(s->h,2,b,&c,&a,&t,&x,&ctx)); if(!a) DIE("no action");
  inb(s,b[0].d.p,b[0].d.n,0,0);
  if(a==1){ if(t!=0x80000005) DIE("pong type"); push(o,b[0].d.p,b[0].d.n); WebSocketCompleteAction(s->h,ctx,b[0].d.n); continue; }
  if(a==3){ if(!b[0].d.n) DIE("empty read"); n=s->pn; if(!n){ WebSocketCompleteAction(s->h,ctx,0); return 0; } if(n>b[0].d.n)n=b[0].d.n; n=1+rand()%n; if(rand()%3==0&&n>7)n=1+rand()%7; memcpy(b[0].d.p,s->pipe,n); memmove(s->pipe,s->pipe+n,s->pn-n); s->pn-=n; WebSocketCompleteAction(s->h,ctx,n); continue; }
  if(a!=4) DIE("recv action %d",a); *type=t; *status=b[0].c.s;
  if(t<=0x80000004){ s->msg=realloc(s->msg,s->mn+b[0].d.n+1); if(b[0].d.n) memcpy(s->msg+s->mn,b[0].d.p,b[0].d.n); s->mn+=b[0].d.n; }
  WebSocketCompleteAction(s->h,ctx,b[0].d.n); return 1; } }
static void mk(struct side*s,int server,int nomask){ PROP p[4]; static BOOL yes=TRUE; int n=3; memset(s,0,sizeof*s); s->rs=256+rand()%(rand()%2?20000:300); s->ss=16+rand()%(rand()%2?70000:200); if(s->ss>65536)s->ss=65536;
  s->memsize=s->rs+s->ss+144; s->mem=malloc(s->memsize); p[0].t=0;p[0].v=&s->rs;p[0].s=4; p[1].t=1;p[1].v=&s->ss;p[1].s=4; p[2].t=3;p[2].v=&s->mem;p[2].s=s->memsize; if(nomask){p[3].t=2;p[3].v=&yes;p[3].s=4;n=4;}
  HR((server?WebSocketCreateServerHandle:WebSocketCreateClientHandle)(p,n,&s->h)); }
int main(void){ HMODULE m=LoadLibraryA("websocket.dll"); int round; ULONG msgs=0,bytes=0,pings=0;
#define G(n) if(!(n=(t##n)GetProcAddress(m,#n))) DIE("missing %s",#n);
 G(WebSocketCreateClientHandle)G(WebSocketCreateServerHandle)G(WebSocketBeginClientHandshake)G(WebSocketEndClientHandshake)G(WebSocketBeginServerHandshake)G(WebSocketEndServerHandshake)G(WebSocketSend)G(WebSocketReceive)G(WebSocketGetAction)G(WebSocketCompleteAction)G(WebSocketAbortHandle)G(WebSocketDeleteHandle)
 srand(7);
 for(round=0;round<400;round++){ struct side c,s; HDR in[2]={{"Connection",10,"Upgrade",7},{"Upgrade",7,"websocket",9}},*ex,*rs,rq[6]; ULONG en,rn; int k;
  mk(&c,0,round%5==0); mk(&s,1,0);
  HR(WebSocketBeginClientHandshake(c.h,0,0,0,0,in,2,&ex,&en)); if(en!=2) DIE("headers %lu",en); rq[0]=in[0];rq[1]=in[1];rq[2]=ex[0];rq[3]=ex[1];
  HR(WebSocketBeginServerHandshake(s.h,0,0,0,rq,4,&rs,&rn)); HR(WebSocketEndServerHandshake(s.h)); HR(WebSocketEndClientHandshake(c.h,rs,rn,0,0,0));
  for(k=0;k<12;k++){ struct side*f=k&1?&s:&c,*t=k&1?&c:&s; int txt=rand()%2, frag=1+rand()%3,i; ULONG n=rand()%3?rand()%400:rand()%150000,off=0,type; USHORT st; BYTE*d=malloc(n+1); BUF b;
   for(ULONG j=0;j<n;j++) d[j]=txt?(BYTE)('a'+rand()%26):(BYTE)rand(); if(txt) for(ULONG j=0;j+4<n;j+=9) memcpy(d+j,"\xf0\x9f\x98\x80",4);
   t->mn=0;
   for(i=0;i<frag;i++){ ULONG part=i==frag-1?n-off:(n-off)/2; int r; b.d.p=d+off;b.d.n=part; HR(WebSocketSend(f->h,(txt?0x80000000:0x80000002)+(i<frag-1),&b,(void*)0x1234)); while((r=sendq(f,t,d,n))==1); if(r!=2) DIE("send not finished"); off+=part;
     if(rand()%2&&f->ss>=131){ BYTE pl[125]; ULONG pn=rand()%126; memset(pl,k,pn); b.d.p=pl;b.d.n=pn; HR(WebSocketSend(f->h,0x80000005,&b,(void*)0x1234)); while(sendq(f,t,0,0)==1); f->pings++; } }
   for(;;){ HR(WebSocketReceive(t->h,0,0)); if(!recvq(t,f,&type,&st)) DIE("message incomplete"); if(type==0x80000005) continue; if((type>=0x80000002)==txt) DIE("wrong type"); if(!(type&1)) break; }
   if(t->mn!=n||memcmp(t->msg,d,n)) DIE("round %d data differs %lu/%lu",round,t->mn,n);
   msgs++; bytes+=n;
   for(;;){ HR(WebSocketReceive(t->h,0,0)); if(!recvq(t,f,&type,&st)) break; if(type!=0x80000005) DIE("trailing %#lx",type); }
   { ULONG got=0; for(;;){ HR(WebSocketReceive(f->h,0,0)); if(!recvq(f,t,&type,&st)) break; if(type!=0x80000005) DIE("pong type %#lx",type); got++; } if(got!=f->pings) DIE("pongs %lu of %lu",got,f->pings); pings+=got; f->pings=0; }
   free(d); }
  { BUF b; BYTE why[123]; ULONG n=rand()%124,type; USHORT st=0; memset(why,'z',n); b.c.p=why;b.c.n=n;b.c.s=1000; s.mn=0; HR(WebSocketSend(c.h,0x80000004,&b,(void*)0x1234)); while(sendq(&c,&s,0,0)==1); HR(WebSocketReceive(s.h,0,0)); if(!recvq(&s,&c,&type,&st)||type!=0x80000004||st!=1000||s.mn!=n) DIE("close %#lx %u",type,st);
    if(WebSocketSend(c.h,0x80000000,&b,0)>=0) DIE("send after close"); }
  WebSocketAbortHandle(c.h); { BUF b; ULONG cn=1,t; int a=9; void*x,*y; HR(WebSocketGetAction(c.h,2,&b,&cn,&a,&t,&x,&y)); if(a) DIE("action after abort"); }
  WebSocketDeleteHandle(c.h); WebSocketDeleteHandle(s.h); free(c.mem);free(s.mem);free(c.pipe);free(s.pipe);free(c.msg);free(s.msg); }
 printf("stress ok: %d-bit, %lu messages, %lu bytes, %lu pings\n",(int)sizeof(void*)*8,msgs,bytes,pings); return 0; }
