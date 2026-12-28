#include <stdarg.h>
#pragma code_seg(".x")
extern "C" unsigned __int64 *sub_14010de10(void);
#pragma code_seg()
extern "C" __declspec(dllimport) int __stdio_common_vsprintf(unsigned __int64, char *, unsigned __int64, const char *, void *, va_list);
extern "C" int sub_140170f40(int, int, int);
extern "C" void sub_140170df0(int, int, int, const char *, char *);
extern "C" char g_140fc6ead[];
extern "C" char g_140fc812c[];
#pragma code_seg(".x")
static __forceinline int vsl(char *b, unsigned __int64 n, const char *f, void *l, va_list a) { int r = __stdio_common_vsprintf(*sub_14010de10() | 1, b, n, f, l, a); return r; }
static __forceinline int vs(char *b, unsigned __int64 n, const char *f, va_list a) { return vsl(b, n, f, 0, a); }
#pragma code_seg()
extern "C" void sub_140176920(void *unused, const char *fmt, ...)
{
    char buf[0x200];
    if (!fmt) fmt = g_140fc6ead;
    va_list va;
    va_start(va, fmt);
    vs(buf, 0x1ff, fmt, va);
    va_end(va);
    buf[0x1ff] = 0;
    if (sub_140170f40(4, 3, 0))
        sub_140170df0(4, 3, 0, g_140fc812c, buf);
}
