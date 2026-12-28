typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef void (*F)(void*,int,int,int,u64); struct S{char p0[0xb8]; F f; void* c; char p1[0x2a8-0xc8]; int a,b,d; u32 e;};
void sub_140ba9330(struct S* s){ if(s->f) s->f(s->c,s->a,s->b,s->d,s->e); }
