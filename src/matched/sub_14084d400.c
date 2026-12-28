typedef unsigned char u8; typedef unsigned int u32; typedef unsigned __int64 u64;
#define P(b,o) (*(char**)((char*)(b)+(o)))
inline bool hb(char* m,int i){ return (*(u32*)(m+0x10)&(1u<<(i%32)))!=0; }
void sub_140b04570(void* u, void* t);
void sub_140af92b0(int n,int v,void* t);
void sub_14084d400(char* m, void* t){ if(hb(m,0)) sub_140af92b0(0x1,*(int*)(m+0x18),t); if(hb(m,1)) sub_140af92b0(0x2,*(int*)(m+0x1c),t);
 char* u=P(m,0x8); if(u && *(u64*)(u+0x8)) sub_140b04570(m+0x8,t);
}
