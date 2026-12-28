typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
void sub_140b9adb0(u8** c, u8* e){ u8* p=*c; while(p<e){ u8 ch=*p; if(ch!=' ' && (u8)(ch-9)>4) break; p++; *c=p; } }
