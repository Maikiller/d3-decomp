char * sub_140ebb4c0(char *, char *, char *, int);
char * sub_140eb7fc0(char * p, char * item) {
    char * node = sub_140ebb4c0(p, item, *(char * *)(p + 0x8), 0);
    if (*(char * *)(p + 0x8)) *(char * *)*(char * *)(p + 0x8) = node;
    else *(char * *)p = node;
    *(char * *)(p + 0x8) = node;
    return node;
}
