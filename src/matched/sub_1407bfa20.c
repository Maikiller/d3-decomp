typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64;
#define P(b,o) (*(char**)((char*)(b)+(o)))
inline bool hb(char* m,int i){ return (*(u32*)(m+0x10)&(1u<<(i%32)))!=0; }
u8* sub_14072d4e0(int, void*, u8*); u8* sub_1407838c0(int, void*, u8*); u8* sub_140b046f0(void*, u8*);
extern char* g_14178f4a8;
u8* sub_1407bfa20(char* m, u8* t){
 if(hb(m,0)) t=sub_14072d4e0(0x1,P(m,0x18),t);
 if(hb(m,1)) t=sub_1407838c0(0x2,P(m,0x20)?P(m,0x20):P(g_14178f4a8,0x20),t);
 char* u=P(m,0x8); if(u && *(u64*)(u+0x8)) return sub_140b046f0(m+0x8,t);
 return t; }
