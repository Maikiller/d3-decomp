typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define P(o,t) (*(t*)((char*)p+(o)))
typedef struct{int a[4];} E;
int sub_14041ca10(char*p,int i){return ((E*)(p+0x134c))[i].a[0];}
