typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned int u32; typedef unsigned char u8;
typedef struct{char p0[0x10]; u8 f; char p1[0xf]; int k; int p2;}E;
E* sub_1406abd90(E*f,E*l,int*v){ for(;f!=l;++f) if((f->f&1) && f->k==*v) break; return f; }
E* sub_1406abd90_b(E*f,E*l,int*v){ for(;f!=l;++f) if(f->k!=-1 && f->k==*v) break; return f; }
