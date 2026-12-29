void sub_140d9fa60(char *);
void sub_140da0d60(char *, char *, int);
void sub_140da0410(char *p, int n) {
    sub_140d9fa60(p);
    sub_140da0d60(p, *(char **)(p + 0x10), n);
}
