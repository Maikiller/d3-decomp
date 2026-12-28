typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#pragma code_seg(".aux")
static __forceinline u64 mix(u64 k){ k^=k>>33; k*=0xff51afd7ed558ccdULL; k^=k>>33; k*=0xc4ceb9fe1a85ec53ULL; k^=k>>33; return k; }
#pragma code_seg()
void sub_140c15a20(u64* out, u64 a, u64 b, u64 seed){ u64 h2=b^seed, h1=a^seed; h1+=h2; u64 t=h1+h2; h1=mix(h1); t=mix(t); h1+=t; out[0]=h1; out[1]=t+h1; }
