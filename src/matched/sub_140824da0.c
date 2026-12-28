typedef unsigned char u8; typedef unsigned int u32; typedef unsigned __int64 u64;
#define P(b,o) (*(char**)((char*)(b)+(o)))
inline bool hb(char* m,int i){ return (*(u32*)(m+0x10)&(1u<<(i%32)))!=0; }
void sub_140b04570(void* u, void* t);
void sub_140af93d0(int n,void* v,void* t);
void sub_140824da0(char* m, void* t){ if(hb(m,0)) sub_140af93d0(0x2,P(m,0x18),t);
 char* u=P(m,0x8); if(u && *(u64*)(u+0x8)) sub_140b04570(m+0x8,t);
}
