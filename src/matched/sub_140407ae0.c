extern "C" void sub_140174030(void *, void *);
extern "C" void sub_140407ae0(char *l) {
    while (*(int *)(l + 0x10)) {
        char *n = *(char **)l;
        *(char **)l = *(char **)(n + 0x238);
        if (!*(char **)l)
            *(void **)(l + 0x8) = 0;
        else
            *(void **)(*(char **)l + 0x230) = 0;
        --*(int *)(l + 0x10);
        sub_140174030(*(void **)(l + 0x18), n);
    }
    *(void **)(l + 0x18) = 0;
}
