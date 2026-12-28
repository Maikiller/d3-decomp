typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned char u8;
int sub_140120230(void*); void sub_14012f6e0(void*); void del(void*,u64);
int f(char*p){ int r=sub_140120230(p+0x48); if(!r && p){ sub_14012f6e0(p); del(p,0x50); } return r; }
