typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
void sub_140189220(void*,void*,void*);
struct Str{ void *d; Str(); ~Str(); };
struct S{ void *v; Str s; S(void*b,void*c); };
S::S(void*b,void*c){ sub_140189220(this,b,c); }
