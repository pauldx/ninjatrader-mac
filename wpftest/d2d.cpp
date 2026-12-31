#define INITGUID
#include <windows.h>
#include <d3d10_1.h>
#include <d3d11.h>
#include <d2d1.h>
#include <wincodec.h>
#include <stdio.h>
#define S(n,e) do{ HRESULT h_=(e); printf("%-46s %08lx\n",n,(unsigned long)h_); fflush(stdout);}while(0)
static void dxgi(ID2D1Factory*f,IDXGISurface*s,const char*n,D2D1_RENDER_TARGET_TYPE t){ ID2D1RenderTarget*r=0; char b[80];
 D2D1_RENDER_TARGET_PROPERTIES p={t,{DXGI_FORMAT_UNKNOWN,D2D1_ALPHA_MODE_PREMULTIPLIED},96,96,D2D1_RENDER_TARGET_USAGE_NONE,D2D1_FEATURE_LEVEL_DEFAULT};
 sprintf(b,"%s rt type %d",n,t); S(b,f->CreateDxgiSurfaceRenderTarget(s,&p,&r)); if(r){ D2D1_COLOR_F c={1,0,0,1}; r->BeginDraw(); r->Clear(&c); sprintf(b,"%s EndDraw",n); S(b,r->EndDraw()); r->Release(); } }
typedef HRESULT (WINAPI *PC)(IDXGIAdapter*,D3D10_DRIVER_TYPE,HMODULE,UINT,D3D10_FEATURE_LEVEL1,UINT,ID3D10Device1**);
typedef HRESULT (WINAPI *PF)(D2D1_FACTORY_TYPE,REFIID,const D2D1_FACTORY_OPTIONS*,void**);
int main(){ PC pCreate=(PC)(void*)GetProcAddress(LoadLibraryA("d3d10_1.dll"),"D3D10CreateDevice1"); PF pFac=(PF)(void*)GetProcAddress(LoadLibraryA("d2d1.dll"),"D2D1CreateFactory"); CoInitializeEx(0,COINIT_MULTITHREADED); ID2D1Factory*f=0; S("D2D1CreateFactory",pFac(D2D1_FACTORY_TYPE_MULTI_THREADED,IID_ID2D1Factory,0,(void**)&f)); if(!f) return 1;
 IWICImagingFactory*w=0; CoCreateInstance(CLSID_WICImagingFactory,0,CLSCTX_INPROC_SERVER,IID_IWICImagingFactory,(void**)&w); IWICBitmap*b=0;
 if(w) S("WIC CreateBitmap",w->CreateBitmap(256,256,GUID_WICPixelFormat32bppPBGRA,WICBitmapCacheOnLoad,&b));
 for(int t=0;b&&t<3;t++){ ID2D1RenderTarget*r=0; D2D1_RENDER_TARGET_PROPERTIES p={(D2D1_RENDER_TARGET_TYPE)t,{DXGI_FORMAT_UNKNOWN,D2D1_ALPHA_MODE_UNKNOWN},0,0,D2D1_RENDER_TARGET_USAGE_NONE,D2D1_FEATURE_LEVEL_DEFAULT}; char n[60]; sprintf(n,"WIC rt type %d",t); S(n,f->CreateWicBitmapRenderTarget(b,&p,&r)); if(r){ D2D1_COLOR_F c={1,0,0,1}; r->BeginDraw(); r->Clear(&c); S("  EndDraw",r->EndDraw()); r->Release(); } }
 D3D10_FEATURE_LEVEL1 fl[]={D3D10_FEATURE_LEVEL_10_1,D3D10_FEATURE_LEVEL_10_0,D3D10_FEATURE_LEVEL_9_3}; D3D10_DRIVER_TYPE dt[]={D3D10_DRIVER_TYPE_HARDWARE,D3D10_DRIVER_TYPE_WARP};
 for(int k=0;k<2;k++) for(int i=0;i<3;i++){ ID3D10Device1*d=0; char n[80]; sprintf(n,"D3D10.1 %s fl %x",k?"WARP":"HW",fl[i]); S(n,pCreate(0,dt[k],0,D3D10_CREATE_DEVICE_BGRA_SUPPORT,fl[i],D3D10_1_SDK_VERSION,&d)); if(!d) continue;
  for(int m=0;m<2;m++){ D3D10_TEXTURE2D_DESC q={256,256,1,1,DXGI_FORMAT_B8G8R8A8_UNORM,{1,0},D3D10_USAGE_DEFAULT,D3D10_BIND_RENDER_TARGET|D3D10_BIND_SHADER_RESOURCE,0,(UINT)(m?D3D10_RESOURCE_MISC_SHARED:0)}; ID3D10Texture2D*x=0; S(m?"  shared texture":"  texture",d->CreateTexture2D(&q,0,&x)); if(x){ IDXGISurface*s=0; x->QueryInterface(IID_IDXGISurface,(void**)&s); if(m){ IDXGIResource*rr=0; HANDLE h=0; x->QueryInterface(IID_IDXGIResource,(void**)&rr); if(rr) S("  GetSharedHandle",rr->GetSharedHandle(&h)); } if(s) dxgi(f,s,"  dxgi",D2D1_RENDER_TARGET_TYPE_DEFAULT); } } d->Release(); }
 return 0; }
