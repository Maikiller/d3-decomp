typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef void (*F)(void*); struct S{F f; void* a; void* b;};
void sub_140c6ec30(struct S* s){ if(s->a && s->f) s->f(s->a); s->f=0; s->a=0; s->b=0; }
