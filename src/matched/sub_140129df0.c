#include <stdarg.h>
#pragma code_seg(".x")
extern "C" unsigned __int64 *sub_14010de10(void);
#pragma code_seg()
extern "C" __declspec(dllimport) int __stdio_common_vsprintf(unsigned __int64, char *, unsigned __int64, const char *, void *, va_list);
extern "C" void sub_14010f400(char *, const char *, int);
extern "C" void *sub_140110500(char *);
extern "C" void sub_140129cb0(void *, char *, void *, void *);
extern "C" char g_140fc6ead[];
extern "C" char g_140fc8098[];
#pragma code_seg(".x")
static __forceinline int vsl(char *b, unsigned __int64 n, const char *f, void *l, va_list a) { int r = __stdio_common_vsprintf(*sub_14010de10() | 1, b, n, f, l, a); return r; }
static __forceinline int vs(char *b, unsigned __int64 n, const char *f, va_list a) { return vsl(b, n, f, 0, a); }
#pragma code_seg()
struct S { void *p0; void *p8; };
extern "C" void sub_140129df0(S *s, const char *fmt, ...)
{
    char out[16];
    char buf[0x200];
    if (!fmt) fmt = g_140fc6ead;
    va_list va;
    va_start(va, fmt);
    vs(buf, 0x1fd, fmt, va);
    va_end(va);
    buf[0x1fd] = 0;
    sub_14010f400(buf, g_140fc8098, 0x200);
    sub_140129cb0(s->p8, buf, sub_140110500(buf), out);
}
