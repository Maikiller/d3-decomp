#include <stdarg.h>
extern void sub_140ca7080(void*,void*,void*,va_list);
void sub_140ca6bb0(void*p,void*q,void*r,...){ va_list va; va_start(va,r); sub_140ca7080(p,q,r,va); }
