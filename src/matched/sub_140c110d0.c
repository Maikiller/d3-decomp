extern "C" int sub_140c11180(void *, void *, unsigned char, void *, int, void *, void *);
extern "C" void sub_140c13840(int, void *);
extern "C" void (*g_140fc1788)(int);

extern "C" int sub_140c110d0(void *p, void *q, unsigned char b, void *c, int n, void *d, void *e) {
    volatile int attempt = 0;
    int result;
    for (;;) {
        __try {
            result = sub_140c11180(p, q, b, c, n, d, e);
            sub_140c13840(attempt, *((void **)p + 1));
            break;
        } __except(1) {
            g_140fc1788(0x1f4);
        }
    }
    return result;
}
