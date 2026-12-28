// flags: /O2 /TP /GS-
#include <stdarg.h>
extern "C" void g(void*,int,void*);
extern "C" void sub_140c2c550(void* a,int b,...){ va_list v; va_start(v,b); g(a,b,va_arg(v,void*)); va_end(v); }
