typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
#pragma code_seg(".aux")
static __forceinline int* mn(int* x,int* y){ return *y<*x?y:x; }
#pragma code_seg()
int sub_140af7680(int* a){ int v=a[10]; if(v==0x7fffffff) return -1; return a[11]-a[6]-a[2]+a[4]+v; }
int sub_140af7680_b(int* a){ int v=a[12]; if(v==0x7fffffff) return -1; return a[11]-a[6]-a[2]+a[4]+v; }
void sub_140af7680_c(char* a, int n){ int m; int b; F(i64,a,0x10)+=F(int,a,0x2c); F(int,a,0x28)=n; m=*mn(&n,&F(int,a,0x30)); b=F(int,a,0x18); F(u8,a,0x24)=0;
 if(m<b){ F(int,a,0x2c)=b-m; F(i64,a,0x10)-=(b-m); } else F(int,a,0x2c)=0; }
