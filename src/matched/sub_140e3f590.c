typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;typedef long long s64;
typedef struct{u32 lo; u16 mid; u16 hi;}K; char sub_140e3f590(K a,K b){ if(a.hi==b.hi && a.lo==b.lo && a.mid==b.mid) return 0; return 1; }
