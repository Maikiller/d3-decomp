typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned char u8;
void sub_140123620(void*,void*,u64);
u8 f(char*p,void*d,int n){ if(n>0){ sub_140123620(p+8,d,n); *(int*)(p+0x28)+=n; } return 1; }
