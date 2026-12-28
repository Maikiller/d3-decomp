typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
struct A{char p[0x11628]; u32 t;}; struct B{char p[0x14]; u32 n;}; struct S{char p0[0x5c]; u16 fl; u8 e; char p1[0xb0-0x5f]; struct A* a; char p2[0x288-0xb8]; struct B* b;};
int sub_140d140d0(struct S* s,u8* o){ u32 t=(s->fl&0x400)?0:s->a->t; if(t>=s->b->n && !s->e){ *o=1; return 0; } *o=0; return 0; }
