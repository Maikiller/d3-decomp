extern void g_target(void *, void *, int);
void sub_140b96070(void *a, void *b, int c)
{
    *(int *)((char *)a + 0x40) = c; g_target(a, b, c);
}
