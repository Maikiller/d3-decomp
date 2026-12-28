typedef unsigned long long u64; typedef long long i64; typedef unsigned u32; typedef unsigned char u8;
#define F(T,p,o) (*(T*)((char*)(p)+(o)))
#define X extern "C"
struct __declspec(code_seg("hlp")) M{ char d[0x58]; ~M(); };
struct __declspec(code_seg("hlp")) N{ char d[0x80]; ~N(); };
struct El{ char d[0x58]; };
struct Tag{};
X void sub_1401f07b0(El*,El*,Tag); X void sub_140175be0(void*); X void sub_1401fceb0(void*,int);
struct __declspec(code_seg("hlp")) V{ El* p; u64 n; i64 cap; __forceinline ~V(){ sub_1401f07b0(p,p+n,Tag()); if(cap>=0){ sub_140175be0(p); p=0; } } };
struct __declspec(code_seg("hlp")) Base{ char d[0xa58]; virtual ~Base(); };
struct __declspec(code_seg("hlp")) W : Base { M a; V v; M b; N c; N e; void* q; int nq;
  __declspec(code_seg(".text$mn")) virtual ~W(); };
__declspec(code_seg(".text$mn")) W::~W(){ sub_1401fceb0(q,nq); q=0; nq=0; }
