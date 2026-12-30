char * sub_14011fc20(char *);
void sub_1404b9290(char *, char * *, char * *);
char * sub_1405c4470(char * p, char * out) {
    char * a = *(char * *)(p + 0x748);
    char * b = sub_14011fc20(p);
    sub_1404b9290(out, &b, &a);
    return out;
}
