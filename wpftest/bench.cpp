// Draws a chart-like frame (candles, grid, area, labels) again and again and prints the time per frame.
#define INITGUID
#include <windows.h>
#include <d3d11.h>
#include <d2d1.h>
#include <dwrite.h>
#include <stdio.h>
#include <math.h>
static LRESULT CALLBACK wp(HWND h,UINT m,WPARAM w,LPARAM l){ return DefWindowProcA(h,m,w,l); }
static double now(){ LARGE_INTEGER f,c; QueryPerformanceFrequency(&f); QueryPerformanceCounter(&c); return 1000.0*c.QuadPart/f.QuadPart; }
int main(int n,char**v){ int frames=n>1?atoi(v[1]):100; const char*parts=n>2?v[2]:"rlatp"; CoInitialize(0);
 WNDCLASSA wc={}; wc.lpfnWndProc=wp; wc.lpszClassName="b"; RegisterClassA(&wc); HWND w=CreateWindowA("b","bench",WS_POPUP|WS_VISIBLE,50,50,1093,805,0,0,0,0);
 DXGI_SWAP_CHAIN_DESC d={}; d.BufferDesc.Width=1093; d.BufferDesc.Height=805; d.BufferDesc.Format=DXGI_FORMAT_B8G8R8A8_UNORM; d.SampleDesc.Count=1; d.BufferUsage=DXGI_USAGE_RENDER_TARGET_OUTPUT; d.BufferCount=1; d.OutputWindow=w; d.Windowed=TRUE;
 ID3D11Device*dev; IDXGISwapChain*sc; ID3D11DeviceContext*dc; D3D_FEATURE_LEVEL fl=D3D_FEATURE_LEVEL_10_0; HRESULT h=D3D11CreateDeviceAndSwapChain(0,D3D_DRIVER_TYPE_HARDWARE,0,D3D11_CREATE_DEVICE_BGRA_SUPPORT,&fl,1,D3D11_SDK_VERSION,&d,&sc,&dev,0,&dc); if(FAILED(h)){printf("device %08lx\n",h);return 1;}
 ID2D1Factory*f; D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,__uuidof(ID2D1Factory),0,(void**)&f); IDXGISurface*s; sc->GetBuffer(0,__uuidof(IDXGISurface),(void**)&s); ID2D1RenderTarget*t;
 D2D1_RENDER_TARGET_PROPERTIES p=D2D1::RenderTargetProperties(D2D1_RENDER_TARGET_TYPE_DEFAULT,D2D1::PixelFormat(DXGI_FORMAT_UNKNOWN,D2D1_ALPHA_MODE_PREMULTIPLIED)); h=f->CreateDxgiSurfaceRenderTarget(s,&p,&t); if(FAILED(h)){printf("rt %08lx\n",h);return 1;}
 IDWriteFactory*dw; IDWriteTextFormat*tf; DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED,__uuidof(IDWriteFactory),(IUnknown**)&dw); dw->CreateTextFormat(L"Tahoma",0,DWRITE_FONT_WEIGHT_NORMAL,DWRITE_FONT_STYLE_NORMAL,DWRITE_FONT_STRETCH_NORMAL,12,L"en-us",&tf);
 ID2D1SolidColorBrush*g,*r,*k; t->CreateSolidColorBrush(D2D1::ColorF(0,.8f,0),&g); t->CreateSolidColorBrush(D2D1::ColorF(1,0,0),&r); t->CreateSolidColorBrush(D2D1::ColorF(0,0,0),&k);
 MSG m; double t0=now(),worst=0,dr=0,pr=0; for(int i=0;i<frames;i++){ double a=now(); while(PeekMessageA(&m,0,0,0,PM_REMOVE)) DispatchMessageA(&m);
  t->BeginDraw(); t->Clear(D2D1::ColorF(1,1,1));
  if(strchr(parts,'r')) for(int c=0;c<150;c++){ float x=10+c*7,y=300+100*sinf((c+i)*.1f); t->FillRectangle(D2D1::RectF(x,y,x+5,y+30),c&1?g:r); t->FillRectangle(D2D1::RectF(x,800-c%50*3,x+5,800),k); }
  if(strchr(parts,'l')) for(int c=0;c<150;c++){ float x=12.5f+c*7,y=300+100*sinf((c+i)*.1f); t->DrawLine(D2D1::Point2F(x,y-10),D2D1::Point2F(x,y+40),c&1?g:r,1); }
  if(strchr(parts,'a')){ ID2D1PathGeometry*pg; ID2D1GeometrySink*k2; f->CreatePathGeometry(&pg); pg->Open(&k2); k2->BeginFigure(D2D1::Point2F(0,800),D2D1_FIGURE_BEGIN_FILLED); for(int c=0;c<500;c++) k2->AddLine(D2D1::Point2F(c*2,200+50*sinf(c*.3f))); k2->AddLine(D2D1::Point2F(1000,800)); k2->EndFigure(D2D1_FIGURE_END_CLOSED); k2->Close(); t->FillGeometry(pg,g); t->DrawGeometry(pg,k,1); k2->Release(); pg->Release(); }
  if(strchr(parts,'t')) for(int c=0;c<60;c++){ WCHAR b[32]; int l=swprintf(b,32,L"%d.%02d",27000+c*10+i,c); t->DrawText(b,l,tf,D2D1::RectF(1000,c*13,1090,c*13+13),k); }
  h=t->EndDraw(); double b=now(); if(strchr(parts,'p')) h=sc->Present(0,0); double e=now(); dr+=b-a; pr+=e-b; if(i>5&&e-a>worst)worst=e-a; if(FAILED(h)){printf("draw %08lx\n",h);return 1;} }
 double e=now(); printf("%-6s %6.2f ms/frame  draw %6.2f  present %6.2f  worst %6.2f\n",parts,(e-t0)/frames,dr/frames,pr/frames,worst); }
