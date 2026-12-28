typedef unsigned __int64 u64;
typedef __int64 i64;
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct O O;
typedef struct V { void (*del)(O *, int); } V;
struct O { V *vt; };
void sub_140ad8d60(char *p, O *n)
{
    O *o = *(O **)(p + 0x10);
    if (n != o) {
        if (o) o->vt->del(o, 1);
        *(O **)(p + 0x10) = n;
    }
}
