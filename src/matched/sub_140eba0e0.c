#include <stdarg.h>
extern void g(void*, void*, va_list);
void sub_140eba0e0(void *a, void *b, ...){ va_list ap; va_start(ap,b); g(a,b,ap); }
