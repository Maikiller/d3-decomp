typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
void sub_140bf5fb0(s64* mx, s64* v, s64* d){ *v+=*d; if(*v>*mx) *v=*mx; }
