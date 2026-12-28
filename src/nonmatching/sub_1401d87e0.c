extern void *g_1417a0180;
extern void sub_1406ff870(void *, void **);

void sub_1401d87e0(char *p)
{
    if (*(int *)p) {
        void *value = *(void **)(p + 8);
        if (value) sub_1406ff870(g_1417a0180, &value);
    }
}
