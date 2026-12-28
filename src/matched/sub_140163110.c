#include <stdarg.h>
typedef struct _iobuf FILE;
#pragma code_seg(".x")
extern "C" unsigned __int64 *sub_14010de10(void);
#pragma code_seg()
extern "C" __declspec(dllimport) int __stdio_common_vfprintf(unsigned __int64, FILE *, const char *, void *, va_list);
#pragma code_seg(".x")
static __forceinline int vfl(FILE *s, const char *f, void *l, va_list a) { return __stdio_common_vfprintf(*sub_14010de10(), s, f, l, a); }
static __forceinline int vf(FILE *s, const char *f, va_list a) { return vfl(s, f, 0, a); }
#pragma code_seg()
extern "C" int sub_140163110(FILE *s, const char *fmt, ...)
{
    int r;
    va_list va;
    va_start(va, fmt);
    r = vf(s, fmt, va);
    va_end(va);
    return r;
}
