typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct O O; typedef int (*F)(void*,O*); struct H{u64 a; F f; char p[0x70]; int v;}; struct O{char p0[0x2e8]; struct H* h; char p1[0x64c-0x2f0]; int k;};
int sub_140c41730(void* c,O* o){ struct H* h=o->h; if(h->f){ int r=h->f(c,o); if(r) return r; h=o->h; } if(o->k<0) o->k=h->v; return 0; }
