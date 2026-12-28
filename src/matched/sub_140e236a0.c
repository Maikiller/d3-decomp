int sub_140e23780(void *, int, int, char *, char *);
int sub_140e236a0(char *p, int a, int b) {
    return sub_140e23780(*(void **)p, a, b, p + 0x8, p + 0x50);
}
