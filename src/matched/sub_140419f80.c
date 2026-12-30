extern int g_1416c5a98;
extern char g_1416c59d8[];
extern int sub_14041c800(int);
extern void sub_14041dfd0(int);
struct E { int v; char pad[28]; };
void sub_140419f80(void) {
    int n = sub_14041c800(g_1416c5a98) + 1;
    if (n >= 6) n = 0;
    sub_14041dfd0(g_1416c5a98 = ((E *)g_1416c59d8)[n].v);
}
