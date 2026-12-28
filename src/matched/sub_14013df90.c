#include <stdarg.h>
#pragma code_seg(".x")
extern "C" unsigned __int64 *sub_14013df80(void);
#pragma code_seg()
extern "C" __declspec(dllimport) int __stdio_common_vsprintf_s(unsigned __int64, char *, unsigned __int64, const char *, void *, va_list);
#pragma code_seg(".x")
static __forceinline int vsl(char *b, unsigned __int64 n, const char *f, void *l, va_list a) { return __stdio_common_vsprintf_s(*sub_14013df80(), b, n, f, l, a); }
static __forceinline int vs(char *b, unsigned __int64 n, const char *f, va_list a) { return vsl(b, n, f, 0, a); }
static __forceinline int vs0(char *b, const char *f, va_list a) { return vs(b, (unsigned __int64)-1, f, a); }
#pragma code_seg()
extern "C" int sub_14013df90(char *s, const char *fmt, ...)
{
    int r;
    va_list va;
    va_start(va, fmt);
    r = vs0(s, fmt, va);
    va_end(va);
    return r;
}
