extern char g_1418080d4;
extern void (*g_140fc2010)(void);
void sub_14092c7c0(void)
{
    if (g_1418080d4) {
        g_140fc2010();
        g_1418080d4 = 0;
    }
}
