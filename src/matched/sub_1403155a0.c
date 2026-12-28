typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct{char p[0x18]; u64 k; char q[0x18];} E; E* sub_1403155a0(E *f, E *l, E *v){ for(;f!=l;++f) if(f->k==v->k) break; return f; }
