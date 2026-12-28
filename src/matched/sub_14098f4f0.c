extern "C" void sub_140721b00(void *);
extern "C" void *memset(void *, int, unsigned __int64);
extern "C" void *g_14180aec8;
extern "C" void sub_14098f4f0(char *p) {
    sub_140721b00(p);
    *(int *)(p + 0x14) = 0;
    *(__int64 *)(p + 0x18) = 0;
    *(bool *)(p + 0x28) = false;
    *(void **)(p + 0x20) = g_14180aec8;
    memset(p + 0x10, 0, 4);
}
