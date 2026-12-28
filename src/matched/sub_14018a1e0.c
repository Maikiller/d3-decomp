extern "C" void sub_14018a070(void *);
extern "C" void sub_14018a170(void *, unsigned int, unsigned __int64);
extern "C" void sub_14018a1e0(void *w, const unsigned char *s, unsigned __int64 n)
{
    sub_14018a070(w);
    while (n > 4) {
        sub_14018a170(w, (((((s[1] | (s[0] << 8)) << 8) | s[2]) << 8) | s[3]), 0x20);
        s += 4;
        n -= 4;
    }
    if (n) {
        unsigned int u = 0;
        unsigned __int64 bits = n * 8;
        do {
            u = (u << 8) | *s++;
        } while (--n);
        sub_14018a170(w, u, bits);
    }
}
