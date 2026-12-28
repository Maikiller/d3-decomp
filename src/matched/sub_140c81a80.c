typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct{char p[0xc0];} E; struct S{char p0[8]; u8 ok; char p1[0x11834-9]; int def; char p2[0x11aa8-0x11838]; E e[8];};
int sub_140c81a80(struct S* s,int i,E** o){ if(!i) i=s->def; if(!s->ok) return 0x43; if(o && (u32)(i-1)<=7){ *o=&s->e[i-1]; return 0; } return 0x1f; }
