typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned char u8;
void sub_14013b5c0(int);
void f(char*p){ if(*(u64*)(p+8)){ sub_14013b5c0(*(int*)p); *(int*)p=0; *(u64*)(p+8)=0; } }
