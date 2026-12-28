/* flags: /O2 /GS- */
#include <stdarg.h>
extern void g(void*, void*, va_list);
void sub_140c34a60(void *a, void *b, ...){ va_list ap; va_start(ap,b); g(a,b,ap); }
