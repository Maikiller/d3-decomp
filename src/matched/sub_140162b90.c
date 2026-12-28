#include <stdarg.h>
char a(int);
char b(int);
void c(char,int,const char*,void*,va_list);
void d(int);
void f(int id, const char *fmt, void *x, ...){ if(a(id)){ if(b(id)){ va_list ap; va_start(ap,x); c(1,id,fmt,x,ap); } d(id); } }
