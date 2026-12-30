char *sub_14036fb10(void);
void sub_14031cb80(void);
void *sub_1401ba3b0(void);
void sub_140316230(void *);
void sub_14031a9f0(int x) {
    if (x) return;
    char *q = *(char **)(sub_14036fb10() + 0x20);
    char **p = (char **)*(void **)(q + 0x10);
    if ((*(int (**)(void *))(*p + 0x20))(p)) sub_14031cb80();
    else sub_140316230(sub_1401ba3b0());
}
