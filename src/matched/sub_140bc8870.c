typedef struct V { void **vt; } V;
extern V g_1414124b0;
void sub_140c29660(void *);
void sub_140bc8870(void *p)
{
    if (p) {
        sub_140c29660(p);
        ((void (*)(V *, void *))g_1414124b0.vt[7])(&g_1414124b0, p);
    }
}
