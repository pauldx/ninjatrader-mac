#include <ApplicationServices/ApplicationServices.h>
#include <stdio.h>
#include <string.h>
int main(void){ CFArrayRef l=CGWindowListCopyWindowInfo(kCGWindowListOptionAll,kCGNullWindowID);
 for(CFIndex i=0;l&&i<CFArrayGetCount(l);i++){ CFDictionaryRef w=CFArrayGetValueAtIndex(l,i); char o[256]="",n[256]="(no title or hidden)"; CGRect r=CGRectZero; int pid=0;
  CFStringRef s=CFDictionaryGetValue(w,kCGWindowOwnerName); if(s)CFStringGetCString(s,o,256,kCFStringEncodingUTF8);
  s=CFDictionaryGetValue(w,kCGWindowName); if(s)CFStringGetCString(s,n,256,kCFStringEncodingUTF8);
  CFNumberRef p=CFDictionaryGetValue(w,kCGWindowOwnerPID); if(p)CFNumberGetValue(p,kCFNumberIntType,&pid);
  CFDictionaryRef b=CFDictionaryGetValue(w,kCGWindowBounds); if(b)CGRectMakeWithDictionaryRepresentation(b,&r);
  CFBooleanRef v=CFDictionaryGetValue(w,kCGWindowIsOnscreen);
  if(strcasestr(o,"ninja")||strcasestr(o,"wine")) printf("%s pid=%d | %s | onscreen=%d | %.0fx%.0f at %.0f,%.0f\n",o,pid,n,v?CFBooleanGetValue(v):0,r.size.width,r.size.height,r.origin.x,r.origin.y);
 } return 0; }
