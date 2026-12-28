typedef unsigned __int64 u64;
typedef __int64 i64;
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct O O;
typedef struct V { void (*del)(O *, int); } V;
struct O { V *vt; };
void sub_140ae2c00(O **f, O **l)
{
    while (f != l) { O *o = *f++; if (o) o->vt->del(o, 1); }
}
