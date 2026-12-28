typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
void sub_14017dac0(void*,const char*); void sub_14017dbf0(void*,u64); extern const char g_140fc6ead[];
struct Str{ void *d; Str(const char*s){sub_14017dac0(this,s);} ~Str(); void add(u64 s){sub_14017dbf0(this,s);} };
struct O{ Str f(u64 *p); };
Str O::f(u64 *p){ Str r(g_140fc6ead); if(*p) r.add(*p); return r; }
