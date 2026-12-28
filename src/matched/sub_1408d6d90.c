typedef unsigned char u8; typedef unsigned int u32; typedef unsigned __int64 u64;
#define P(b,o) (*(char**)((char*)(b)+(o)))
u8* sub_140af8830(u32 v, u8* t);
u8* sub_14085d0b0(void* m, u8* t);
inline u8* wt(u32 v, u8* t){ if(v<0x80){ *t=(u8)v; return t+1; } if(v<0x4000){ t[0]=(u8)(v|0x80); t[1]=(u8)(v>>7); return t+2; } return sub_140af8830(v,t); }
inline u8* wv(u32 v, u8* t){ if(v<0x80){ *t=(u8)v; return t+1; } return sub_140af8830(v,t); }
u8* sub_1408d6d90(int n, char* m, u8* t){ t=wt((u32)((n<<3)|2),t); t=wv(*(int*)(m+0x12c),t); return sub_14085d0b0(m,t); }
