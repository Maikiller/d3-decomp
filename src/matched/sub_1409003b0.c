#include <stdarg.h>
extern void sub_140c15c70(void*,void*,void*,va_list);
void sub_1409003b0(void*p,void*q,void*r,...){ va_list va; va_start(va,r); sub_140c15c70(p,q,r,va); }
