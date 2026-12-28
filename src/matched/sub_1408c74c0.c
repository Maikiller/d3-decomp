typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define D(p,o) (*(int*)((char*)(p)+(o)))
#define U(p,o) (*(u32*)((char*)(p)+(o)))
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
#define F(p,o) (*(float*)((char*)(p)+(o)))
#pragma code_seg(".aux")
struct Pz { u64 v; __forceinline Pz():v(0) {} ~Pz(); };
struct Q3 { u64 a,b,c; __forceinline Q3():a(0),b(0),c(0){} ~Q3(); }; struct S { u64 k; Q3 q; S(); };
#pragma code_seg()
S::S() { k=0x7fffffff; }  /* sub_1408c74c0 */
