extern char *g_14181dc28, *g_14181dc30;
extern void (*g_140fc16f0)(char *);
void sub_140c67400(void) {
    if (g_14181dc28) { g_140fc16f0(g_14181dc28);
        g_14181dc28 = 0;
        g_14181dc30 = 0;
    }
}
