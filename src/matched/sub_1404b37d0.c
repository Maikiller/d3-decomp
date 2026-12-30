extern char *sub_14036fb10(void);
extern void sub_1405252f0(void *, int);
extern int sub_1406e8f10(void);
extern void sub_140525400(void *, int);
extern void sub_140525790(void *, int);
void sub_1404b37d0(void) {
    void *p = *(void **)(*(char **)(sub_14036fb10() + 0x20) + 0x20);
    sub_1405252f0(p, 8);
    sub_140525400(p, sub_1406e8f10());
    sub_140525790(p, 0);
}
