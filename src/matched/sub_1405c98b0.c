int sub_1405c7eb0(char *);
void sub_14028a120(char *, int);
void sub_1405c7e80(char *);
void sub_1405c93a0(char *);
void sub_1405c98b0(char * p) {
    int id = sub_1405c7eb0(p);
    if (id != -1) {
        sub_14028a120(p + 0x20, id);
        sub_1405c7e80(p);
        sub_1405c93a0(p);
    }
}
