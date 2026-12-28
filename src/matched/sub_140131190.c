typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned char u8;
extern u64 g_total; extern char g_st[]; unsigned sub_14011fe70(void); void sub_1401311e0(void*,unsigned); void sub_140131b60(void*);
void f(u64 x){ unsigned t; g_total+=x; t=sub_14011fe70(); if(t-*(unsigned*)(g_st+(u64)*(unsigned*)(g_st+0x350)*16+0x28)>100){ sub_1401311e0(g_st,t); sub_140131b60(g_st); } }
