void sub_1401895e0(char *, char *, char *, int, char *, int);
char * sub_140733fd0(char * p, char * name, char * type, int offset, char * value, int size, int flags, int extra) {
    sub_1401895e0(p, name, type, offset, value, flags | 1);
    *(int *)(p + 0x50) = size;
    *(int *)(p + 0x78) = extra;
    return p;
}
