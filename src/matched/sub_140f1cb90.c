typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64;
#define P(b,o) (*(char**)((char*)(b)+(o)))
inline bool hb(char* m,int i){ return (*(u32*)(m+0x10)&(1u<<(i%32)))!=0; }
u8* sub_14092f2b0(int, void*, u8*); u8* sub_140af8830(u32, u8*); u8* sub_140b046f0(void*, u8*);
extern char* g_1418726c0;
inline u8* wv(u32 v, u8* t){ if(v<0x80){ *t=(u8)v; return t+1; } return sub_140af8830(v,t); }
u8* sub_140f1cb90(char* m, u8* t){
 if(hb(m,0)) t=sub_14092f2b0(0x1,P(m,0x18)?P(m,0x18):P(g_1418726c0,0x18),t);
 if(hb(m,1)){ u32 v=*(u32*)(m+0x20); t=wv(0x10,t); t=wv(v,t); }
 char* u=P(m,0x8); if(u && *(u64*)(u+0x8)) return sub_140b046f0(m+0x8,t);
 return t; }
