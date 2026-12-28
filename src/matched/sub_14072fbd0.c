typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
void sub_1401204a0(void*); void sub_1401204b0(void*); extern char g_141708940[];
typedef struct { u32 lo:2; u32 n:25; u32 hi:5; } B;
struct __declspec(code_seg("hlp")) L{void*c; __forceinline L(void*p):c(p){sub_1401204a0(c);} __forceinline ~L(){sub_1401204b0(c);}};
B *sub_14072fbd0(B *p){ L l(g_141708940); p->n++; return p; }
