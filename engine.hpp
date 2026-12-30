#pragma once
#define NOMINMAX
#include <windows.h>
#include <windowsx.h>
#include <commctrl.h>
#include <d2d1.h>
#include <dwrite.h>
#include <wincodec.h>
#include <wrl/client.h>
#include <string>
#include <vector>
#include <map>
#include <memory>
#include <algorithm>
#include <functional>
#include <thread>
#include <chrono>
#include <cmath>
#include "blo.h"
#pragma comment(lib,"d2d1")
#pragma comment(lib,"dwrite")
#pragma comment(lib,"windowscodecs")
#pragma comment(lib,"ole32")
#pragma comment(lib,"comctl32")
#pragma comment(lib,"user32")
#pragma comment(lib,"gdi32")
#pragma comment(lib,"shell32")
namespace blo {
using namespace std;
using namespace D2D1;
using Microsoft::WRL::ComPtr;
using Box=D2D1_RECT_F;
using Str=wstring;
using U=unsigned;
inline Box rect(float x,float y,float w,float h){return RectF(x,y,x+w,y+h);}
inline float width(Box b){return b.right-b.left;}
inline float height(Box b){return b.bottom-b.top;}
inline bool inside(Box a,float x,float y){return x>=a.left&&x<a.right&&y>=a.top&&y<a.bottom;}
inline Str directory(){wchar_t s[32768];GetModuleFileNameW(nullptr,s,32768);Str path=s;return path.substr(0,path.rfind(L'\\')+1);}
inline void check(HRESULT r){if(FAILED(r))throw r;}
struct Image{UINT w=0,h=0;vector<BYTE> bytes;};
inline Image decode(const Str& path){
 Image t;ComPtr<IWICImagingFactory> f;ComPtr<IWICBitmapDecoder>d;ComPtr<IWICBitmapFrameDecode> frame;ComPtr<IWICFormatConverter> cv;
 check(CoCreateInstance(CLSID_WICImagingFactory,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&f)));
 check(f->CreateDecoderFromFilename(path.c_str(),nullptr,GENERIC_READ,WICDecodeMetadataCacheOnDemand,&d));
 check(d->GetFrame(0,&frame));check(frame->GetSize(&t.w,&t.h));
 if(!t.w||!t.h||uint64_t(t.w)*t.h>32000000)throw E_INVALIDARG;
 check(f->CreateFormatConverter(&cv));check(cv->Initialize(frame.Get(),GUID_WICPixelFormat32bppPBGRA,WICBitmapDitherTypeNone,nullptr,0,WICBitmapPaletteTypeCustom));
 t.bytes.resize(t.w*t.h*4);check(cv->CopyPixels(nullptr,t.w*4,(UINT)t.bytes.size(),t.bytes.data()));return t;
}
struct Canvas{
 virtual void fill(Box,U,float=0,float=1)=0;
 virtual void edge(Box,U,float,float=1)=0;
 virtual void text(const Str&,Box,float,U,bool=false,int=0)=0;
 virtual void line(float,float,float,float,U,float=1)=0;
 virtual void image(Box,float=1)=0;
 virtual void clip(Box)=0;virtual void pop()=0;
 virtual ~Canvas()=default;
};
struct Engine:Canvas{
 HWND hwnd{};float scale=1;bool accelerated=false;
 ComPtr<ID2D1Factory> f;ComPtr<IDWriteFactory> dw;ComPtr<ID2D1HwndRenderTarget> rt;
 ComPtr<ID2D1Bitmap> bitmap;ComPtr<ID2D1SolidColorBrush> brush;
 map<pair<int,int>,ComPtr<IDWriteTextFormat>> fonts;
 ComPtr<ID2D1PathGeometry> drop;
 void init(HWND h){
  hwnd=h;scale=GetDpiForWindow(h)/96.f;
  check(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,f.GetAddressOf()));
  check(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED,__uuidof(IDWriteFactory),(IUnknown**)dw.GetAddressOf()));
  check(f->CreatePathGeometry(&drop));ComPtr<ID2D1GeometrySink> s;drop->Open(&s);
  s->BeginFigure(Point2F(34,1),D2D1_FIGURE_BEGIN_FILLED);
  s->AddBezier(BezierSegment(Point2F(30,17),Point2F(4,33),Point2F(4,50)));
  s->AddBezier(BezierSegment(Point2F(4,87),Point2F(60,87),Point2F(60,50)));
  s->AddBezier(BezierSegment(Point2F(60,34),Point2F(40,17),Point2F(34,1)));
  s->EndFigure(D2D1_FIGURE_END_CLOSED);
  s->BeginFigure(Point2F(38,24),D2D1_FIGURE_BEGIN_FILLED);
  s->AddBezier(BezierSegment(Point2F(36,42),Point2F(2,49),Point2F(33,69)));
  s->AddBezier(BezierSegment(Point2F(18,55),Point2F(42,43),Point2F(38,24)));
  s->EndFigure(D2D1_FIGURE_END_CLOSED);s->Close();
 }
 void resize(){
  RECT r;GetClientRect(hwnd,&r);scale=GetDpiForWindow(hwnd)/96.f;
  auto size=SizeU(max(1L,r.right),max(1L,r.bottom));
  if(!rt){
   for(auto type:{D2D1_RENDER_TARGET_TYPE_HARDWARE,D2D1_RENDER_TARGET_TYPE_SOFTWARE}){
    if(SUCCEEDED(f->CreateHwndRenderTarget(RenderTargetProperties(type),HwndRenderTargetProperties(hwnd,size,D2D1_PRESENT_OPTIONS_RETAIN_CONTENTS),&rt))){
      accelerated=type==D2D1_RENDER_TARGET_TYPE_HARDWARE;break;
    }
   }
   if(!rt)throw E_FAIL;
   check(rt->CreateSolidColorBrush(ColorF(0u),&brush));
  }else rt->Resize(size);
  rt->SetDpi(scale*96,scale*96);
 }
 ID2D1Brush* ink(U c,float alpha=1){brush->SetColor(ColorF(c,alpha));return brush.Get();}
 void upload(const Image& im){
  if(!rt||im.bytes.empty())return;bitmap.Reset();
  auto bp=BitmapProperties(PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,D2D1_ALPHA_MODE_PREMULTIPLIED),96,96);
  check(rt->CreateBitmap(SizeU(im.w,im.h),im.bytes.data(),im.w*4,bp,&bitmap));
 }
 void image(Box b,float a=1)override{if(bitmap)rt->DrawBitmap(bitmap.Get(),b,a);}
 void clip(Box b)override{rt->PushAxisAlignedClip(b,D2D1_ANTIALIAS_MODE_ALIASED);}
 void pop()override{rt->PopAxisAlignedClip();}
 void fill(Box b,U c,float radius=0,float a=1)override{
  if(radius)rt->FillRoundedRectangle(RoundedRect(b,radius,radius),ink(c,a));else rt->FillRectangle(b,ink(c,a));
 }
 void edge(Box b,U c,float radius,float a=1)override{rt->DrawRoundedRectangle(RoundedRect(b,radius,radius),ink(c,a));}
 void line(float x,float y,float u,float v,U c,float a=1)override{rt->DrawLine(Point2F(x,y),Point2F(u,v),ink(c,a));}
 void text(const Str& s,Box b,float size,U c,bool center=false,int style=0)override{
  if(s.empty()||width(b)<=0)return;
  auto &fmt=fonts[{int(size*10),style}];
  if(!fmt){
   check(dw->CreateTextFormat(style==1?L"Georgia":style==2?L"Segoe MDL2 Assets":L"Segoe UI",nullptr,
   style==3||style==1?DWRITE_FONT_WEIGHT_SEMI_BOLD:DWRITE_FONT_WEIGHT_NORMAL,DWRITE_FONT_STYLE_NORMAL,DWRITE_FONT_STRETCH_NORMAL,size,L"en-us",&fmt));
   fmt->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);fmt->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
  }
  fmt->SetTextAlignment(center?DWRITE_TEXT_ALIGNMENT_CENTER:DWRITE_TEXT_ALIGNMENT_LEADING);
  rt->DrawText(s.data(),(UINT)s.size(),fmt.Get(),b,ink(c),D2D1_DRAW_TEXT_OPTIONS_CLIP);
 }
 void logo(float x,float y,float h,U c){
  rt->SetTransform(Matrix3x2F::Scale(h/80,h/80)*Matrix3x2F::Translation(x,y));
  rt->FillGeometry(drop.Get(),ink(c));rt->SetTransform(Matrix3x2F::Identity());
 }
 bool frame(Box dirty,function<void()> draw){
  if(!rt)resize();
  rt->BeginDraw();clip(dirty);draw();pop();
  if(rt->EndDraw()==D2DERR_RECREATE_TARGET){bitmap.Reset();brush.Reset();rt.Reset();return false;}
  return true;
 }
};
}
