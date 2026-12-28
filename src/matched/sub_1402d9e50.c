typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
void sub_140173530(void*); void sub_140172f30(void*); void sub_1402da2e0(void*);
#pragma code_seg(".aux")
struct Pz { void *v; __forceinline ~Pz() { v = 0; } };
struct Al { u64 d[5]; void *alloc(int); __forceinline ~Al() { sub_140172f30(this); } };
struct Cb : Pz { int n; Al a; __forceinline ~Cb() { n = 0; v = a.alloc(0); } };
struct Ct { Cb b; __forceinline ~Ct() {} };
struct M { char d[8]; __forceinline ~M() { sub_140173530(this); } };
struct S { char p0[0x10]; Ct c; M m; ~S(); };
#pragma code_seg()
S::~S() { sub_1402da2e0(this); }
