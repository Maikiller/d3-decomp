extern "C" void sub_1407347b0(int, void *);
extern "C" char *sub_1406fe1c0(void *, int, int);
extern "C" void sub_1406ff870(void *, char **);
extern "C" void *g_1417b0070;
struct Ref {
    char *item;
    __forceinline Ref(int i) : item(sub_1406fe1c0(g_1417b0070, i, 0)) {}
    __forceinline ~Ref() { char *tmp = item; sub_1406ff870(g_1417b0070, &tmp); }
};
struct Pair { int lo, hi; };
__forceinline int GetHi(int k) { Pair pair; sub_1407347b0(k, &pair); return pair.hi; }
extern "C" int sub_140734370(int *p) {
    if (*p != 1) return -1;
    Ref ref(GetHi(*(int *)((char *)p + 0x4)));
    return *(int *)(ref.item + 0x1c);
}
