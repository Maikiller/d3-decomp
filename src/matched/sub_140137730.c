typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned char u8;
typedef struct{u64 a,b;}X; typedef struct{X m0; X m1; double d;}R;
void f(char*s,R*src){ char*o; if(src) *(R*)(s+0x68)=*src; o=*(char**)(s+0x20);
 if(o) *(char**)(s+0x68)=*(char**)(s+0x10)+(*(int*)(o+0xc)+(i64)0x18); else *(char**)(s+0x68)=*(char**)(s+0x10)+0x18; }
