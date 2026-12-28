extern char g_data;
extern void (*g_pfn)(void *);
void sub_140c720bc(void *a)
{
    g_pfn(&g_data);
}
