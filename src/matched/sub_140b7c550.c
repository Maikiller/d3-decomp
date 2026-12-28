typedef struct V { void **vt; } V;
extern V g_1414124b0;
void sub_140b7c160(void *);
void sub_140b7c550(void *p)
{
    if (p) {
        sub_140b7c160(p);
        ((void (*)(V *, void *))g_1414124b0.vt[7])(&g_1414124b0, p);
    }
}
