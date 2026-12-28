typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned char u8;
void sub_140130c40(void*); u8 sub_1401331c0(void*); void sub_14013b480(void*);
u8 f(char*p){ u8 r; char*o; if(*(void**)(p+0x38)) sub_140130c40(*(void**)(p+0x38)); r=sub_1401331c0(p); o=*(char**)(p+0x38); if(o){ if(!r) o[8]=r; sub_14013b480(*(void**)(p+0x38)); } return r; }
