typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned int u32; typedef unsigned char u8;
void sub_14062d260(char*c,int i){ if(i>=0 && i<*(int*)(c+0x8b0)){ *(int*)(*(char**)(c+0x8a8)+(i64)i*16+0xc)=0; if(*(int*)(c+0x8c0)>i) *(int*)(c+0x8c0)=i; } }
