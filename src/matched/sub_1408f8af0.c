extern "C" __declspec(dllimport) int __stdcall lstrcmpA(const char *, const char *);
struct S100 { char s[0x100]; };
struct It { char name[0x80]; int type; char p[0x34]; int n; char p1[0xc]; S100 *arr; };
struct H { char p[0x18]; It *items; int n; };
struct E { char p[0x18]; int found; char name[0x80]; };
extern void *g_7a5f20;
extern "C" H *f_6fe1c0(void *m, int k, int z);
extern "C" void f_6ff870(void *m, H **h);
extern "C" void f_10fb00(char *d, char *s, int n);
struct Ref {
    H *p;
    __forceinline Ref(int id) : p(f_6fe1c0(g_7a5f20, id, 0)) {}
    __forceinline ~Ref() { f_6ff870(g_7a5f20, &p); }
};
void f(E *e, int *id, const char *str)
{
    Ref h(*id);
    int i, j;
    for (i = 0; i < h.p->n; i++) {
        It *it = &h.p->items[i];
        if (it->type == 4) {
            for (j = 0; j < it->n; j++) {
                if (!lstrcmpA(it->arr[j].s, str)) {
                    e->found = 1;
                    f_10fb00(e->name, it->name, 0x80);
                    return;
                }
            }
        }
    }
    e->found = 0;
}
