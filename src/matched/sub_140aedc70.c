extern void sub_140ae2430(char *, void *);
void sub_140aedc70(char *p, int n) {
    struct { char *p;
    int n;
    } arg = {p,n};
    sub_140ae2430(*(char **)(*(char **)(p + 0x10) + 0x90) + 0x80, &arg);
}
