extern void (*g_pfn)(void *);
void sub_140c2b700(void *a, void *b)
{
    g_pfn(b);
}
