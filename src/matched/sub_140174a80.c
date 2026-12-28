typedef unsigned long long u64; typedef long long i64; typedef unsigned u32; typedef unsigned char u8;
#define F(T,p,o) (*(T*)((char*)(p)+(o)))
#define X extern "C"
struct S1{ char d[0x10]; __declspec(dllimport) S1(const char*); };
struct S2{ char d[0x40]; __declspec(dllimport) S2(const S1&); __declspec(dllimport) void normalize(); __declspec(dllimport) ~S2(); };
X const void* sub_140175270(S2*);
X int sub_14010f5e0(char*, int, const void*, int, const char*, int*);
X void sub_140174a80(char* dst, u64 n){
  if(n==1) return;
  S1 a(dst); S2 b(a); b.normalize();
  const void* w=sub_140175270(&b);
  sub_14010f5e0(dst,(int)n-1,w,-1,0,0);
  dst[n-1]=0;
}
