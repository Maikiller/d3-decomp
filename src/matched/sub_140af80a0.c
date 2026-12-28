typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
#pragma code_seg(".aux")
static __forceinline int* mn(int* x,int* y){ return *y<*x?y:x; }
#pragma code_seg()
void sub_140af80a0(char* a){ i64 e=F(i64,a,0x10)+F(int,a,0x2c); int b=F(int,a,0x18); int v; F(i64,a,0x10)=e; v=*mn(&F(int,a,0x28),&F(int,a,0x30));
 if(v<b){ F(int,a,0x2c)=b-v; F(i64,a,0x10)=e-(b-v); } else F(int,a,0x2c)=0; }
