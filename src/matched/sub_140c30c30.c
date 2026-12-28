typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
typedef struct{u8 p0[0x1b3]; u8 f3;} E;
typedef struct{u8 p0[0xd8]; E *a; E *b;} C;
bool sub_140c30c30(C *c){ return (c->a && c->a->f3) || (c->b && c->b->f3); }
