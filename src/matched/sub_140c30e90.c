typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
typedef struct{u8 p0[0x1b1]; u8 f1,f2,f3;} E;
typedef struct{u8 p0[0xd8]; E *a; E *b;} C;
char sub_140c30e90(E *e){ if(e&&e->f1) return 1; return 0; }
