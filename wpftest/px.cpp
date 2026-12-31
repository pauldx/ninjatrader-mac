#define INITGUID
#include <windows.h>
#include <d2d1.h>
#include <wincodec.h>
#include <stdio.h>
int main(){ CoInitialize(0); ID2D1Factory*f; IWICImagingFactory*w; IWICBitmap*b; ID2D1RenderTarget*t; ID2D1SolidColorBrush*s;
 D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,__uuidof(ID2D1Factory),0,(void**)&f);
 CoCreateInstance(CLSID_WICImagingFactory,0,CLSCTX_INPROC_SERVER,__uuidof(IWICImagingFactory),(void**)&w);
 w->CreateBitmap(100,100,GUID_WICPixelFormat32bppPBGRA,WICBitmapCacheOnLoad,&b);
 D2D1_RENDER_TARGET_PROPERTIES p=D2D1::RenderTargetProperties(D2D1_RENDER_TARGET_TYPE_DEFAULT,D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,D2D1_ALPHA_MODE_PREMULTIPLIED));
 HRESULT h=f->CreateWicBitmapRenderTarget(b,p,&t); printf("rt %08lx\n",h); if(FAILED(h))return 1;
 t->BeginDraw(); t->Clear(D2D1::ColorF(0,0,1)); t->CreateSolidColorBrush(D2D1::ColorF(1,0,0),&s);
 t->FillRectangle(D2D1::RectF(0,0,50,100),s); t->DrawLine(D2D1::Point2F(60,50),D2D1::Point2F(95,50),s,10); h=t->EndDraw(); printf("end %08lx\n",h);
 static UINT px[100*100]; b->CopyPixels(0,400,sizeof px,(BYTE*)px);
 int q[][2]={{5,5},{45,90},{25,50},{75,50},{75,10}}; const char*e[]={"ffff0000","ffff0000","ffff0000","ffff0000","ff0000ff"};
 for(int i=0;i<5;i++) printf("%d,%d got %08x want %s\n",q[i][0],q[i][1],px[q[i][1]*100+q[i][0]],e[i]); }
