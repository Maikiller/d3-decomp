typedef __int64 i64; typedef unsigned __int64 u64; typedef unsigned char u8; typedef unsigned int u32;
struct Info { void *q0; char p[0x38]; };
char sub_14011bf50(void *a, Info *i);
struct Mem { void *ptr; int x; int size; };
struct Alloc { virtual void v0(); virtual void *Unlock(void *d, i64 idx, Mem *m); virtual Mem *Lock(i64 idx); };
extern Alloc *g_1413de620;
void sub_140110970(void *p, i64 n, u8 v);
struct Obj { char p[0x10]; i64 f10; int f18; Mem *m; char f28; char p2[0x35]; void *f60; char p3[0x46]; char fae; };
bool sub_14013b310(Obj *o, u8 flag)
{
    Info info;
    i64 idx;
    char r;
    if (!sub_14011bf50(o->f60, &info))
        return false;
    idx = (int)((o->f10 - 1 + o->f18) / o->f18);
    o->m = g_1413de620->Lock(idx);
    if (flag) {
        sub_140110970(o->m->ptr, o->m->size, 0xff);
        r = 1;
    } else r = 0;
    o->f28 = r;
    o->fae = o->f28;
    o->m = (Mem *)g_1413de620->Unlock(info.q0, idx, o->m);
    return true;
}
