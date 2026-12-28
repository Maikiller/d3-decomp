void sub_140ba9330(void *, void *);
unsigned char sub_140ba80b0(char *p, void *arg, int a, int b) {
    *(int *)(p + 0x2a8) = a;
    *(int *)(p + 0x2ac) = b;
    sub_140ba9330(p, arg);
    return 1;
}
