typedef struct V { void **vt; } V;
extern V g_1414124b0;
void sub_140bd0db0(void *);
void sub_140bd1960(void *p)
{
    if (p) {
        sub_140bd0db0(p);
        ((void (*)(V *, void *))g_1414124b0.vt[7])(&g_1414124b0, p);
    }
}
