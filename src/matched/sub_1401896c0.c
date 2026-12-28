typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
struct Str { u64 d[3]; Str(); Str(const char*); ~Str(); const char *c_str(); const char *format(const char*, ...); };
struct O { u64 a; Str s; void *b; u64 c, d, e; void *f; O(void*, void*); };
O::O(void *x, void *y) : a(0), s(""), b(x), c(0), d(0), e(0), f(y) {}
