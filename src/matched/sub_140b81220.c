typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
void sub_140b81220(u64* a, i64 top, i64 hole, u64* v){ while(hole>top){ i64 p=(hole-1)>>1; if(*(u32*)&a[p]>=*(u32*)v) break; a[hole]=a[p]; hole=p; } a[hole]=*v; }
