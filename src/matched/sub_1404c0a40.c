typedef struct { char p[0x54]; int id; char pad[0x190 - 0x58]; } Item;
typedef struct { char p0[0x98]; int count; char p1[0xc]; Item *items; } Def;
typedef struct { unsigned char f; char pad[0x87]; } Flag;
typedef struct { char p0[0x2d0]; Flag *flags; char p1[0x80]; int key; } Obj;
extern void *g_475b90;
extern "C" Obj *f_4bf7d0(void *a);
extern "C" Def *f_6fe1c0(void *m, int k, int z);
extern "C" void f_6ff870(void *m, Def **h);
struct Ref {
    Def *p;
    __forceinline Ref(int k) : p(f_6fe1c0(g_475b90, k, 0)) {}
    __forceinline ~Ref() { f_6ff870(g_475b90, &p); }
};
int f(void *a, int id)
{
    int res = -1;
    Obj *o;
    int i;
    if (id != -1) {
        o = f_4bf7d0(a);
        if (o) {
            Ref d(o->key);
            for (i = 0; i < d.p->count; i++) {
                if ((o->flags[i].f & 1) && d.p->items[i].id == id) {
                    res = i + 0x7d0;
                    break;
                }
            }
        }
    }
    return res;
}
