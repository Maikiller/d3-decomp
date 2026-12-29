unsigned sub_14076e730(void*, int);
unsigned __int64 sub_140841d10(void *p) {
    unsigned v = sub_14076e730(p, 0xfffff5c9);
    unsigned __int64 n = 0;
    while (v) {
        if (v&1) ++n;
        v>>=1;
    }
    return n;
}
