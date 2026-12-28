extern char g_data;
extern void (*g_pfn)(void *);
void sub_140fbf3c0(void *a)
{
    g_pfn(&g_data);
}
