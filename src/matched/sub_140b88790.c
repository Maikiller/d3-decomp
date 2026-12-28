typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
static __inline int lt(u32 a,u32 b){ if(a==1) return 1; if(b==1) return 0; if(a==8) return 1; if(b==8) return 0; if(a==7) return 1; if(b==7) return 0; if(a==2) return 1; if(b==2) return 0; if(a==10) return 1; if(b==10) return 0; if(a==6) return 1; if(b==6) return 0; if(a==5) return 1; if(b==5) return 0; if(a==9) return 1; if(b==9) return 0; if(a==3) return 1; if(b==3) return 0; return a<b; }
void sub_140b88790(u64* f, u64* l){ u64* i; for(i=f+1;i!=l;i++){ u64 v=*i; u64* h=i; while(h!=f && lt((u32)v,*(u32*)(h-1))){ *h=h[-1]; h--; } *h=v; } }
