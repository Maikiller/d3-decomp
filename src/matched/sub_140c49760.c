typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef void (*F)(void*,int,void*,void*); struct H{int a; u32 m; u64 b; F f; F g; void* c;}; struct S{char p[0xe8]; struct H* h;};
int sub_140c49760(struct S* s,int i,void* x){ struct H* h=s->h; if(!h) return 3; if((h->m&(1<<i)) && h->f) h->f(s,i,x,h->c); return 0; }
