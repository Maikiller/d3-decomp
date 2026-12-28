typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned char u8;
u8 sub_140138580(void*,u64);
u8 f(char*p,u64 k,int v){ if(sub_140138580(p,k) && *(int*)(p+8)==v) return 1; return 0; }
