typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef void (*F)(void*,int); typedef struct{char p[0x10]; F *vt;} T; void sub_140328ba0(T *t){ (*t->vt)(&t->vt,0); }
