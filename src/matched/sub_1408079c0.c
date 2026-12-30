extern "C" void *memset(void *, int, unsigned __int64);
extern void sub_140721b00(char *);
extern void *g_14180aec8;
void sub_1408079c0(char *p) {
    sub_140721b00(p);
    *(int *)(p + 0x14) = 0;
    *(char **)(p + 0x18) = 0;
    *(void *volatile *)(p + 0x20) = g_14180aec8;
    *(void *volatile *)(p + 0x28) = g_14180aec8;
    *(int *)(p + 0x30) = 0;
    memset(p + 0x10, 0, 4);
}
