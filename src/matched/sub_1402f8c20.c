#include <stdarg.h>
extern void sub_140c15ce0(void*,void*,void*,va_list);
void sub_1402f8c20(void*p,void*q,void*r,...){ va_list va; va_start(va,r); sub_140c15ce0(p,q,r,va); }
