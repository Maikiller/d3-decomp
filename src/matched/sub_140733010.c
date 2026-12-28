typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
char *sub_14017dce0(void*);
struct Tmp{ void *d[2]; ~Tmp() noexcept(false); };
struct Str{ void *d; Str(char*s); ~Str(); };
struct O{ virtual void v0(); virtual void v1(); virtual void v2(); virtual Tmp get(); Str name(); };
Str O::name(){ return Str(sub_14017dce0(&get())); }
