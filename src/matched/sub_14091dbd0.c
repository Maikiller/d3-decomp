extern int (*g_140fc2620)(int);
unsigned char sub_14091dbd0(unsigned short c) {
    if (c == 0x3b) return 1;
    if (c > 0x7e) return 0;
    return g_140fc2620(c) != 0;
}
