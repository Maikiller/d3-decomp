#include <string.h>
#pragma intrinsic(strlen)
extern void G(char *, const char *, __int64);
void f(char *d, unsigned __int64 n, const char *s) { unsigned int l = (unsigned int)strlen(d); if ((unsigned __int64)l + 1 < n) { int a = (int)n - l - 1; int b = (int)strlen(s); G(d + l, s, (b < a ? b : a) + 1); } }
