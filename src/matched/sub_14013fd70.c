typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned char u8;
typedef u8 (*F)(char*,char*);
u8 f(char*s,char*p){ char*o=*(char**)(s+8);
 if(o){ u8 r=(*(F*)(o+*(int*)p))(o,p); if(r) *(u64*)(p+0x50)-=*(u64*)(*(char**)(p+8)+0xe0); return r; } return 0; }
