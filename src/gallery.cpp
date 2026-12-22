#include "gallery.h"
#include "scene_catalog.h"
#include "ui_theme.h"
#include <algorithm>
#include <array>
namespace worlds {
namespace {
using namespace shellmenu;
struct Browser {
 Gallery& result;
 HWND dialog{},list{};
 HIMAGELIST images{};
 std::array<int,std::size(visualizations)> image{};
 ~Browser(){if(images)ImageList_Destroy(images);}
 int selected()const{
  int row=ListView_GetNextItem(list,-1,LVNI_SELECTED);
  LVITEMW item{};item.mask=LVIF_PARAM;item.iItem=row;
  return row>=0&&ListView_GetItem(list,&item)?int(item.lParam):-1;
 }
 bool favorite(Scene s)const{return std::find(result.favorites.begin(),result.favorites.end(),s)!=result.favorites.end();}
 void update(){
  int i=selected();
  EnableWindow(GetDlgItem(dialog,IDOK),i>=0);
  EnableWindow(GetDlgItem(dialog,302),i>=0);
  EnableWindow(GetDlgItem(dialog,305),result.favorites.size()>=4);
  EnableWindow(GetDlgItem(dialog,304),result.favorites.size()>=2);
  SetDlgItemTextW(dialog,302,i>=0&&favorite(visualizations[i].scene)?L"Remove favorite":L"Add to favorites");
 }
 void populate(Scene prefer){
  SendMessageW(list,WM_SETREDRAW,FALSE,0);
  ListView_DeleteAllItems(list);
  int filter=int(SendDlgItemMessageW(dialog,301,CB_GETCURSEL,0,0)),focus=0;
  auto insert=[&](const Visualization& v){
   auto i=&v-visualizations;
   LVITEMW item{};item.mask=LVIF_TEXT|LVIF_IMAGE|LVIF_PARAM;item.iItem=ListView_GetItemCount(list);
   item.iImage=image[i];item.pszText=const_cast<wchar_t*>(v.name);item.lParam=i;
   int index=ListView_InsertItem(list,&item);
   if(v.scene==prefer)focus=index;
  };
  if(filter==4){
   // The order displayed here is the order used by Daily cycle.
   for(auto scene:result.favorites)insert(describe(scene));
  }else for(const auto& v:visualizations){
   if(!builtIn(v.scene))continue;
   bool nature=v.scene==Scene::SwedishChristmas||v.scene==Scene::TropicalParadise||
               v.scene==Scene::ForestWater||v.scene==Scene::TropicalIsland||v.scene==Scene::Aurora;
   bool space=v.solar||v.scene==Scene::Orbit;
   if((filter==1&&!nature)||(filter==2&&!space)||(filter==3&&(nature||space)))continue;
   insert(v);
  }
  if(ListView_GetItemCount(list)){
   ListView_SetItemState(list,focus,LVIS_SELECTED|LVIS_FOCUSED,LVIS_SELECTED|LVIS_FOCUSED);
   ListView_EnsureVisible(list,focus,FALSE);
  }
  SendMessageW(list,WM_SETREDRAW,TRUE,0);InvalidateRect(list,nullptr,TRUE);update();
 }
 void init(HWND window){
  dialog=window;list=GetDlgItem(dialog,303);
  for(auto title:{L"All Worlds",L"Nature",L"Space",L"Abstract",L"Favorites"})
   SendDlgItemMessageW(dialog,301,CB_ADDSTRING,0,(LPARAM)title);
  SendDlgItemMessageW(dialog,301,CB_SETCURSEL,0,0);
  MONITORINFO m{sizeof(m)};GetMonitorInfoW(MonitorFromWindow(GetParent(dialog),MONITOR_DEFAULTTONEAREST),&m);
  RECT outer{},owner{};GetWindowRect(dialog,&outer);GetWindowRect(GetParent(dialog),&owner);
  int dw=outer.right-outer.left,dh=outer.bottom-outer.top;
  int w=std::min(dw,int(m.rcWork.right-m.rcWork.left)),h=std::min(dh,int(m.rcWork.bottom-m.rcWork.top));
  int x=std::clamp(int((owner.left+owner.right-w)/2),int(m.rcWork.left),int(m.rcWork.right)-w);
  int y=std::clamp(int((owner.top+owner.bottom-h)/2),int(m.rcWork.top),int(m.rcWork.bottom)-h);
  SetWindowPos(dialog,nullptr,x,y,w,h,SWP_NOZORDER|SWP_NOACTIVATE);
  if(w<dw)ShowWindow(GetDlgItem(dialog,306),SW_HIDE);
  for(auto id:{302,303,304,305,IDOK,IDCANCEL}){
   auto ctl=GetDlgItem(dialog,id);RECT rc{};GetWindowRect(ctl,&rc);
   MapWindowPoints(nullptr,dialog,(POINT*)&rc,2);
   int dx=(id==302||id==IDOK||id==IDCANCEL)?w-dw:0;
   int dy=(id!=302&&id!=303)?h-dh:0;
   MoveWindow(ctl,rc.left+dx,rc.top+dy,rc.right-rc.left+(id==303?w-dw:0),rc.bottom-rc.top+(id==303?h-dh:0),TRUE);
  }
  RECT r{};GetClientRect(list,&r);
  int scale=GetDpiForWindow(dialog),gap=MulDiv(16,scale,96);
  int width=(r.right-GetSystemMetricsForDpi(SM_CXVSCROLL,scale)-4*gap-4)/4;
  int height=width*9/16;
  images=ImageList_Create(width,height,ILC_COLOR32,27,1);
  ListView_SetImageList(list,images,LVSIL_NORMAL);
  ListView_SetIconSpacing(list,width+gap,height+MulDiv(43,scale,96));
  ListView_SetExtendedListViewStyle(list,LVS_EX_DOUBLEBUFFER);
  ListView_SetBkColor(list,ui::background);ListView_SetTextBkColor(list,ui::background);
  ListView_SetTextColor(list,ui::foreground);
  for(int i=0;i<int(std::size(visualizations));++i){
   auto& v=visualizations[i];if(!builtIn(v.scene))continue;
   auto key=L"WORLD_"+wide(v.key);CharUpperBuffW(key.data(),DWORD(key.size()));
   HBITMAP bmp=(HBITMAP)LoadImageW(GetModuleHandleW(nullptr),key.c_str(),IMAGE_BITMAP,width,height,LR_CREATEDIBSECTION);
   image[i]=bmp?ImageList_Add(images,bmp,nullptr):-1;
   if(bmp)DeleteObject(bmp);
  }
  populate(result.current);SetFocus(list);
 }
 INT_PTR handle(UINT msg,WPARAM w,LPARAM l){
  if(msg==WM_CTLCOLORDLG)return (INT_PTR)ui::backgroundBrush;
  if(msg==WM_CTLCOLORSTATIC){SetTextColor((HDC)w,ui::foreground);SetBkColor((HDC)w,ui::background);return (INT_PTR)ui::backgroundBrush;}
  if(msg==WM_NOTIFY&&((NMHDR*)l)->hwndFrom==list){
   auto code=((NMHDR*)l)->code;
   if(code==LVN_ITEMCHANGED)update();
   if(code==LVN_ITEMACTIVATE&&selected()>=0){result.choice=selected();EndDialog(dialog,IDOK);return TRUE;}
  }
  if(msg!=WM_COMMAND)return FALSE;
  int id=LOWORD(w),i=selected();
  if(id==IDCANCEL){EndDialog(dialog,IDCANCEL);return TRUE;}
  if(id==301&&HIWORD(w)==CBN_SELCHANGE)populate(result.current);
  if(id==302&&i>=0){
   auto scene=visualizations[i].scene;
   if(favorite(scene))std::erase(result.favorites,scene);else result.favorites.push_back(scene);
   populate(scene);SetFocus(list);
  }
  if(id==305&&result.favorites.size()>=4){
   std::wstring description=L"First four favorites in the order you added them\n";
   const wchar_t* labels[]={L"\n06:00  ",L"\n10:00  ",L"\n17:00  ",L"\n22:00  "};
   for(int slot=0;slot<4;++slot)description+=std::wstring(labels[slot])+describe(result.favorites[slot]).name;
   description+=L"\n\nUse Swedish Christmas throughout December?\nYes or No starts this schedule. Cancel keeps current playback.";
   int answer=MessageBoxW(dialog,description.c_str(),L"Daily cycle",MB_YESNOCANCEL|MB_ICONQUESTION);
   if(answer==IDYES||answer==IDNO){result.dayCycle=true;result.seasonal=answer==IDYES;EndDialog(dialog,IDOK);}
  }
  if(id==304&&result.favorites.size()>=2){result.shuffle=true;EndDialog(dialog,IDOK);}
  if(id==IDOK&&i>=0){result.choice=i;EndDialog(dialog,IDOK);}
  return TRUE;
 }
 static INT_PTR CALLBACK proc(HWND window,UINT msg,WPARAM w,LPARAM l){
  auto self=(Browser*)GetWindowLongPtrW(window,DWLP_USER);
  if(msg==WM_INITDIALOG){
   self=(Browser*)l;SetWindowLongPtrW(window,DWLP_USER,l);self->init(window);return FALSE;
  }
  return self?self->handle(msg,w,l):FALSE;
 }
};
}
bool Gallery::show(HWND owner){
 Browser view{*this};
 return DialogBoxParamW(GetModuleHandleW(nullptr),MAKEINTRESOURCEW(300),owner,Browser::proc,(LPARAM)&view)==IDOK;
}
}
