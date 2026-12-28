extern int sub_140121ed0(void *);
char sub_140b5d080(char *p) {
    *(int *)(p + 0x6b0) = sub_140121ed0(p);
    return 1;
}
