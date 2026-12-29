void sub_140d722e0(char *, char *);
void sub_140d8ac50(char *p) {
    char *q = *(char **)(p + 0x0);
    sub_140d722e0(*(char **)(q + 0x98), *(char **)(p + 0x20));
    *(char **)(p + 0x20) = 0;
    *(int *)(p + 0x18) = 0;
}
