extern void sub_140c44580(char *, int);
int sub_140c31160(char *p, char *q) {
    if (*(void **)(p + 0xc10) != *(void **)(q + 0x48))
        return 0;
    if (q[0x666])
        sub_140c44580(q, 1);
    return 1;
}
