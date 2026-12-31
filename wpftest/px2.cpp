#define INITGUID
#include <windows.h>
#include <d2d1.h>
#include <dwrite.h>
#include <wincodec.h>
#include <stdio.h>
int main(){ CoInitialize(0); ID2D1Factory*f; IWICImagingFactory*w; IWICBitmap*b; ID2D1RenderTarget*t; ID2D1SolidColorBrush*s; IDWriteFactory*dw; IDWriteTextFormat*tf;
 D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,__uuidof(ID2D1Factory),0,(void**)&f); DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED,__uuidof(IDWriteFactory),(IUnknown**)&dw);
 CoCreateInstance(CLSID_WICImagingFactory,0,CLSCTX_INPROC_SERVER,__uuidof(IWICImagingFactory),(void**)&w);
 w->CreateBitmap(200,100,GUID_WICPixelFormat32bppPBGRA,WICBitmapCacheOnLoad,&b);
 f->CreateWicBitmapRenderTarget(b,D2D1::RenderTargetProperties(D2D1_RENDER_TARGET_TYPE_DEFAULT,D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,D2D1_ALPHA_MODE_PREMULTIPLIED)),&t);
 D2D1_GRADIENT_STOP g[2]={{0,{1,0,0,1}},{1,{0,0,1,1}}}; ID2D1GradientStopCollection*gc; ID2D1LinearGradientBrush*lg;
 t->CreateGradientStopCollection(g,2,&gc); t->CreateLinearGradientBrush(D2D1::LinearGradientBrushProperties(D2D1::Point2F(0,0),D2D1::Point2F(100,0)),gc,&lg); t->CreateSolidColorBrush(D2D1::ColorF(1,1,1),&s);
 dw->CreateTextFormat(L"Arial",0,DWRITE_FONT_WEIGHT_BOLD,DWRITE_FONT_STYLE_NORMAL,DWRITE_FONT_STRETCH_NORMAL,40,L"en-us",&tf);
 t->BeginDraw(); t->Clear(D2D1::ColorF(0,0,0)); t->FillRectangle(D2D1::RectF(0,0,100,100),lg); t->DrawText(L"MNQ",3,tf,D2D1::RectF(100,0,200,60),s);
 s->SetColor(D2D1::ColorF(0,1,0)); t->DrawLine(D2D1::Point2F(100,95),D2D1::Point2F(200,95),s,6); printf("end %08lx\n",t->EndDraw());
 static UINT p[200*100]; b->CopyPixels(0,800,sizeof p,(BYTE*)p); int n=0; for(int y=0;y<60;y++)for(int x=100;x<200;x++) n+=(p[y*200+x]&0xffffff)==0xffffff;
 printf("gradient left %08x mid %08x right %08x (want red, purple, blue)\ntext white pixels %d (want >200)\nline %08x (want ff00ff00) background %08x\n",p[50*200+3],p[50*200+50],p[50*200+96],n,p[95*200+150],p[75*200+150]); }
