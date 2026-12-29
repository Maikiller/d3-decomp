extern unsigned char g_141465eb8, g_141465eb9;
extern unsigned char sub_140124b90(void);
unsigned char sub_140124550(void) {
    if (!g_141465eb8) {
        g_141465eb9 = sub_140124b90();
        g_141465eb8 = 1;
    }
    return g_141465eb9;
}
