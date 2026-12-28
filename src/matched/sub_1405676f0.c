typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
void sub_1406fec30(void*,void*,void*);
struct __declspec(code_seg("hlp")) Z{ u64 p; __forceinline Z():p(0){} __forceinline ~Z(){p=0;} };
struct __declspec(code_seg("hlp")) R{ char a[16]; u32 n; u32 x; Z p; u64 y; u32 z; u32 m; Z q; u64 w; };
int sub_1405676f0(void *a, void *b){
 R r; sub_1406fec30(a,b,&r); u32 v=r.n+0x40; return r.m+v; }
