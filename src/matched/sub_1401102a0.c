#include <stdarg.h>
extern int F(char*,int,const char*,va_list);
int f(char* b,int n,const char* fmt,...){
  va_list ap;
  if(!b||!n) return 0;
  if(!fmt){ *b=0; return 0; }
  va_start(ap,fmt);
  return F(b,n,fmt,ap);
}
