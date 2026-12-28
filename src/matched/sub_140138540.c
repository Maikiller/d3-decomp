typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned char u8;
int sub_140110940(void*,const void*,u64); extern const char s1[];
u8 f(char*p){ if(*(int*)(p+0x14) && !sub_140110940(p,s1,4) && *(int*)(p+4)==3) return 1; return 0; }
