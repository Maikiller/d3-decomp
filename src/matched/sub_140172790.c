extern char *g_14146dcc0;
extern void sub_140178df0(void *);
void sub_140172790(void)
{
    char *p = g_14146dcc0;
    if (*(int *)(p + 0x14f4)) {
        sub_140178df0(p + 0x14f8);
        *(int *)(p + 0x1500) = 0;
    }
}
