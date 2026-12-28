typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct{int k; char p[0x14];} E; E* sub_140324ed0(E *f, E *l, int *v){ for(;f!=l;++f) if(f->k==*v) break; return f; }
