typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct{double a; int b;} E0;
#pragma pack(4)
typedef struct{double a; int b;} E;
E* sub_1402a0240(E *f, E *l, E *d){ while(f!=l){ *d=*f; ++f; ++d; } return d; }
