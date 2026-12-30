extern unsigned char g_14181dcc8;
extern void sub_140c71948(void);
extern unsigned char sub_14010eed0();
unsigned char sub_140c70f88(int mode) {
    if (!mode) g_14181dcc8 = 1;
    sub_140c71948();
    if (!sub_14010eed0()) return 0;
    if (!sub_14010eed0()) {
        sub_14010eed0(0);
        return 0;
    }
    return 1;
}
