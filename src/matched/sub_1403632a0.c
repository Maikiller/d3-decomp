char *sub_140197fd0(void);
void sub_14019bff0(void *, int);
void **sub_14036fb10(void);
void sub_140375050(void *);
void sub_1403632a0(int x) {
    char *p = sub_140197fd0();
    sub_14019bff0(p, x);
    if (!*(int *)(p + 0x10)) sub_140375050(*sub_14036fb10());
}
