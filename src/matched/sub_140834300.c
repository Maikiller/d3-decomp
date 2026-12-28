typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
struct N { char p[0x28]; u64 v; char q[0x10]; N *next; };
void sub_140834300(N **l, u64 v)
{
    N *p = l[0];
    N *a, *b;
    do { b = p; a = p; p = p->next; a->v = v; } while (b != l[1]);
}
