typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
typedef struct { char x[128]; } E; E* sub_140b8d6d0(char* a, u32 i){ return F(E*,a,8)+i; }
