typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64;
typedef struct S S;
struct S { char p[0x28]; void (*f)(S*); };
void sub_140d70160(S *s) { if (s && s->f) s->f(s); }
