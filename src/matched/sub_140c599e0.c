extern void *(*g_141414858)(__int64, __int64);

int sub_140c599e0(char *p) {
    void *ptr = g_141414858(1, 0x18);
    *(void **)(p + 0x1a8) = ptr;
    return !ptr ? 0x1b : 0;
}
