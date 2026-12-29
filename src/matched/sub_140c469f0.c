extern void (*g_141414840)(void *);
void sub_140c469f0(char *p)
{
    g_141414840(*(void **)p);
    g_141414840(*(void **)(p + 0x10));
    g_141414840(p);
}
