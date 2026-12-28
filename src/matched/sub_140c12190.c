#include <stdarg.h>
void sub_140c15ce0(char*, int, const char*, va_list);
void sub_140c12190(char* b, const char* f, ...){ va_list a; va_start(a,f); sub_140c15ce0(b,0x100,f,a); va_end(a); }
