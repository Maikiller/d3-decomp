typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
struct S { u64 p0; char *a, *b, *c, *d, *e, *f; char *base; u64 n; u64 cap; char p[0x10]; int fl; };
struct B { char p[0x38]; char *base; u64 n; u64 hw; char q[0x10]; int mode; 
  void set(char *x, u64 y); };
#pragma code_seg(".hlp")
static __forceinline void sg(char *s, char *a, char *b, char *c) { AT(char*,s,8) = a; AT(char*,s,0x10) = b; AT(char*,s,0x18) = c; }
static __forceinline void sp(char *s, char *a, char *b, char *c) { AT(char*,s,0x20) = a; AT(char*,s,0x28) = b; AT(char*,s,0x30) = c; }
#pragma code_seg()
void B::set(char *x, u64 y)
{
    int m = mode;
    if (m & 8) sg((char*)this, base, base + (u64)x, base + n);
    else sg((char*)this, 0, 0, 0);
    if (m & 0x10) sp((char*)this, base, base + y, base + (hw & 0x7fffffffffffffffULL));
    else sp((char*)this, 0, 0, 0);
}
