extern "C" void sub_140721b00(void *);
extern "C" void *memset(void *, int, unsigned __int64);
extern "C" void *g_14180aec8;
extern "C" void sub_140a7c900(char *p) {
    sub_140721b00(p);
    *(int *)(p + 0x14) = 0;
    *(void **)(p + 0x18) = g_14180aec8;
    *(bool *)(p + 0x20) = false;
    memset(p + 0x10, 0, 4);
}
