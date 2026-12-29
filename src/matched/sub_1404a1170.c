int sub_1404a1100(void *);
int sub_1404a1170(char *p) {
    char *q = *(char **)(p + 0x150);
    return q && *(int *)(q + 0x28) >= 0xc8 && !sub_1404a1100(q);
}
