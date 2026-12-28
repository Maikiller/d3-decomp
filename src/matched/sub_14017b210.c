typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#include <string.h>
#pragma intrinsic(strlen)
char sub_14017a420(void*);
#pragma code_seg(".aux")
struct R { u64 d[3]; void init(const char*, u64); __forceinline R(const char *s) { init(s, *s ? strlen(s) : 0); } R(const R&); ~R(); };
#pragma code_seg()
struct K { R f(); };
R K::f()
{
    void *a = this;
    return R(sub_14017a420(a) ? "true" : "false");
}
