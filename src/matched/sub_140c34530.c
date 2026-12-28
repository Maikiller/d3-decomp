typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
typedef struct{u8 p[0xd8]; u64 v;} E;
typedef struct{u8 p[0x60]; E **pp;} S;
void sub_140c34530(S *s){ if(s->pp) (*s->pp)->v=0; }
