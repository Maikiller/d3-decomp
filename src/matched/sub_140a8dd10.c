void sub_140aa0a50(void *);
char *sub_140a8dd10(char *p, void *a, void *b) {
    *(void **)p = a;
    *(void **)(p + 0x8) = b;
    sub_140aa0a50(p + 0x10);
    return p;
}
