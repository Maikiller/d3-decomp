typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned char u8;
void sub_14013b480(void*); void sub_140130c40(void*);
void f(char*p,void*n){ char*o=*(char**)(p+0x30); if(o){ o[8]=0; sub_14013b480(*(void**)(p+0x30)); } *(void**)(p+0x30)=n; if(n) sub_140130c40(n); }
