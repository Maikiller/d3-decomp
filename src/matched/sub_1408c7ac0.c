typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define D(p,o) (*(int*)((char*)(p)+(o)))
#define U(p,o) (*(u32*)((char*)(p)+(o)))
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
#define F(p,o) (*(float*)((char*)(p)+(o)))
#pragma code_seg(".aux")
struct Mi { u64 n; void *a,*b; __forceinline Mi():n(8) { b=0; a=0; } ~Mi(); };
struct M { Mi i; float f; __forceinline M() { f=1.0f; } ~M(); };
struct S { M a; M b; M c; S(); };
#pragma code_seg()
S::S() {}  /* sub_1408c7ac0 */
