#define INITGUID
#include <windows.h>
#include <d2d1.h>
#include <wincodec.h>
#include <stdio.h>
static ID2D1Factory*f; static ID2D1RenderTarget*t; static ID2D1SolidColorBrush*s; static IWICBitmap*b; static UINT p[400*200]; static int bad;
static void poly(const D2D1_POINT_2F*v,int n,float w){ ID2D1PathGeometry*g; ID2D1GeometrySink*k; f->CreatePathGeometry(&g); g->Open(&k); k->BeginFigure(v[0],D2D1_FIGURE_BEGIN_HOLLOW); for(int i=1;i<n;i++)k->AddLine(v[i]); k->EndFigure(D2D1_FIGURE_END_OPEN); k->Close(); t->DrawGeometry(g,s,w); k->Release(); g->Release(); }
static void box(const char*n,int x0,int y0,int x1,int y1,int lo,int hi){ int c=0; for(int y=y0;y<y1;y++)for(int x=x0;x<x1;x++) c+=(p[y*400+x]&0xffffff)!=0; bool ok=c>=lo&&c<=hi; bad+=!ok; printf("%s %s: %d pixels (want %d..%d)\n",ok?"PASS":"FAIL",n,c,lo,hi); }
int main(){ CoInitialize(0); IWICImagingFactory*w; D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,__uuidof(ID2D1Factory),0,(void**)&f);
 CoCreateInstance(CLSID_WICImagingFactory,0,CLSCTX_INPROC_SERVER,__uuidof(IWICImagingFactory),(void**)&w); w->CreateBitmap(400,200,GUID_WICPixelFormat32bppPBGRA,WICBitmapCacheOnLoad,&b);
 f->CreateWicBitmapRenderTarget(b,D2D1::RenderTargetProperties(D2D1_RENDER_TARGET_TYPE_DEFAULT,D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,D2D1_ALPHA_MODE_PREMULTIPLIED)),&t); t->CreateSolidColorBrush(D2D1::ColorF(1,1,1),&s);
 t->BeginDraw(); t->Clear(D2D1::ColorF(0,0,0));
 { D2D1_POINT_2F v[]={{10.5f,50.5f},{40.5f,50.5f},{43.5f,50.5f},{43.5f,90.5f}}; poly(v,4,1); }
 { D2D1_POINT_2F v[]={{80.5f,90.5f},{100.5f,60.5f},{102.5f,57.5f},{120.5f,90.5f}}; poly(v,4,1); }
 { D2D1_POINT_2F v[]={{150.5f,90.5f},{150.5f,50.5f},{150.5f,90.5f}}; poly(v,3,1); }
 { D2D1_POINT_2F v[]={{180.5f,90.5f},{181.5f,50.5f},{182.5f,90.5f}}; poly(v,3,1); }
 { D2D1_POINT_2F v[]={{230,90},{230,50},{230,90}}; poly(v,3,4); }
 { D2D1_POINT_2F v[]={{280,90},{280,50},{320,50}}; poly(v,3,10); }
 { D2D1_POINT_2F v[]={{20,150},{40,150},{40,150},{80,150}}; poly(v,4,4); }
 HRESULT h=t->EndDraw(); b->CopyPixels(0,1600,sizeof p,(BYTE*)p); printf("end %08lx\n",h);
 box("straight then turn, nothing past corner",45,40,75,60,0,0); box("  the line itself",10,45,45,60,40,46);
 box("slanted, nothing past the peak",95,20,130,55,0,0);
 box("reversal, at most 5 px past",140,0,160,44,0,0); box("  the line itself",148,50,153,90,38,44);
 box("sharp spike, at most 5 px past",170,0,195,44,0,0);
 box("reversal width 4, ends 20 px past",220,0,240,29,0,0); box("  extension filled",228,31,232,49,68,76);
 box("square corner filled",275,45,285,55,95,100); box("nothing outside it",260,30,275,100,0,2);
 box("empty segment, line whole",20,148,80,152,236,244);
 puts(bad||h?"LINES FAIL":"LINES PASS"); return bad; }
