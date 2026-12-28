extern char g_140fcf3c0;
extern void * g_1413e07f0;
extern char g_140fcf680;
extern char g_140fb9440;
extern void sub_140c71174(void *);

void sub_14002cdd0(void)
{
    g_1413e07f0 = &g_140fcf3c0;
    g_1413e07f0 = &g_140fcf680;
    sub_140c71174(&g_140fb9440);
}
