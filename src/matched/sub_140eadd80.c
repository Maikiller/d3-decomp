extern unsigned short (*g_140fc2060)(unsigned short);
extern unsigned (*g_140fc20e0)(unsigned);

void sub_140eadd80(char *p, unsigned a, unsigned short b) {
    *(unsigned short *)(p + 0x2) = g_140fc2060(b);
    *(unsigned *)(p + 0x4) = g_140fc20e0(a);
}
