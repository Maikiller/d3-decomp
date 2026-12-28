typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct{double a,b,c;} E;
typedef struct{float x[4]; double d;} F;
F* sub_1402a0200(F *f, F *l, F *d){ while(f!=l){ *d=*f; ++f; ++d; } return d; }
