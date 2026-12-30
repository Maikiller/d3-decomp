void sub_1403e3d70(void *, char **, char *);
unsigned char sub_14090c460(void *p, char *arg) {
    char *result[4];
    sub_1403e3d70(p, result, arg + 0x10);
    if (result[0]) {
        char **q = *(char ***)(result[0] + 0x10);
        (*(void (**)(void *, void *))(*q + 8))(q, arg);
        return 1;
    }
    return 0;
}
