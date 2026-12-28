typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64; typedef long long s64;
typedef struct { int a,b; u64 c; } M; typedef struct O O; typedef struct { void* p[19]; long (*f)(O*,u32,M*,void*,u32); } Vt; struct O { Vt* vt; };
int sub_1403845a0(void* self, O* o, u32 a, u64* out, int* w, int* h, u32 flags){ M m; u32 fl=(flags&1)<<13; long (*fn)(O*,u32,M*,void*,u32)=o->vt->f; if(flags&2) fl|=0x10; if(fn(o,a,&m,0,fl)<0) return 0; *w=m.a; *h=m.b; *out=m.c; return 1; }
