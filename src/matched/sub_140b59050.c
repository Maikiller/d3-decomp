#include <stdarg.h>
void sub_140c15ce0(char*, int, const char*, va_list);
void sub_140b59050(char* b, const char* f, ...){ va_list a; va_start(a,f); sub_140c15ce0(b,0x200,f,a); va_end(a); }
