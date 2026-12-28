typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { int id; char pad[0x94]; } E;
typedef struct { char p0[0x100]; u32 cap; char p1[0x1c]; E *items; } P;
E* sub_140262080(P *p, int h){ if(h != -1 && (h&0xffff) < p->cap) { E *e = p->items + (u16)h; return e->id != h ? 0 : e; } return 0; }
