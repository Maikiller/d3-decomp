extern unsigned int g_141470e38;
int sub_1406ebbe0(int); void sub_1401ed950(void*, unsigned char, void*); void sub_1401eb6f0(void*, unsigned char, void*);
void sub_1401eb670(unsigned char *o, unsigned char a, void *c) {
    if (!sub_1406ebbe0(0x16)) {
        unsigned char v;
        g_141470e38++;
        v = (unsigned char)((unsigned int)(o[0x4ab] * a * 0x10203) >> 24);
        if (v) { sub_1401ed950(o, v, c); sub_1401eb6f0(o, v, c); }
    }
}
