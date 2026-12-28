extern void **g_14146dd08;
extern void sub_140175a70(void);
void sub_140175990(void *p)
{
    if (!g_14146dd08) sub_140175a70();
    g_14146dd08[12] = p;
}
