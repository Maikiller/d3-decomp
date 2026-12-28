typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define D(p,o) (*(int*)((char*)(p)+(o)))
#define U(p,o) (*(u32*)((char*)(p)+(o)))
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
#pragma code_seg(".aux")
struct V { virtual ~V(); };
struct Pt { V *p; __forceinline ~Pt() { delete p; } };
struct S { u64 x,y; Pt m; ~S(); };
#pragma code_seg()
S::~S() {}
