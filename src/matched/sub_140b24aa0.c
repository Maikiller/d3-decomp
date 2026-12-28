extern char g_data;
extern void g_target(void *, void *);
void sub_140b24aa0(void *a, void *b)
{
    g_target(a, &g_data);
}
