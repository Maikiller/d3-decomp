#include <stdarg.h>
extern int sub_140c47d60(void*, void*, void*, va_list);
int sub_140c47ca0(void* a, void* b, void* c, ...) { va_list ap; va_start(ap, c); return sub_140c47d60(a, b, c, ap); }
