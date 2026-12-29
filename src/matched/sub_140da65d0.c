int sub_140da65d0(char *p) {
    typedef void (*Fn)(void *,void *,int);
    char *a = *(char **)(p + 0x8);
    char *b = *(char **)(p + 0x18);
    char *t = *(char **)(b + 0x60);
    (*(Fn *)(t + 0x10))(*(void **)(p + 0x60), *(void **)(a + 0x138), *(int *)(a + 0x140));
    return 0;
}
