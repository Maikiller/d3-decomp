extern "C" void *sub_140af8720(void *, unsigned char *);
extern "C" void *sub_140b046f0(void **, void *);
extern "C" void *sub_14089f470(char *p, unsigned char *out) {
    if (p[0x10] & 1) {
        void *s = *(void **)(p + 0x18);
        *out++ = 0xa;
        out = (unsigned char *)sub_140af8720(s, out);
    }
    void **base = (void **)(p + 0x8);
    if (*base && *(void **)((char *)*base + 0x8))
        return sub_140b046f0(base, out);
    return out;
}
