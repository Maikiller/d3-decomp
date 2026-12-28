typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned char u8;
void sub_140147930(void*); void del(void*,u64);
u8 f(void*a,char*p){ void*o=*(void**)(*(char**)(p+8)+0xb0); if(o){ sub_140147930(o); del(o,0x10); } return 1; }
