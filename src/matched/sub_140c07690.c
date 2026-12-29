extern "C" void *memset(void *, int, unsigned __int64);
extern "C" void __movsb(unsigned char*, const unsigned char*, unsigned __int64);
extern "C" unsigned sub_14019f810(void *);
struct P { void *a; P() : a(0) {} };
extern "C" bool sub_140c07690(char *p) {
    ++*(unsigned *)(p + 0x4c);
    if (*(unsigned *)(p + 0x4c) >= sub_14019f810(p + 8)) return false;
    memset(p + 0x50, 0, 8);
    return true;
}
