typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
int sub_140c246f0(const u8 *s,int i){ const u8 *p=s+i; if((*p&0xc0)==0x80){ do{ p--; }while((*p&0xc0)==0x80); } return (int)(p-s); }
