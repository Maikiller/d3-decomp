extern void sub_140c55650(void *);
extern void (*g_141414840)(void *);
void sub_140c4afe0(char *p)
{
    if (!--*(int *)(p + 0x10)) {
        sub_140c55650(*(void **)p);
        g_141414840(p);
    }
}
