extern unsigned g_14181d920,g_14181d924;
void sub_140c3bd80(void);
void sub_140113190(void);
void sub_140c45c50(int);
void sub_140c2c660(void) {
    if (g_14181d920 && !--g_14181d920) {
        sub_140c3bd80();
        sub_140113190();
        sub_140c45c50(g_14181d924);
        g_14181d924 = 0;
    }
}
