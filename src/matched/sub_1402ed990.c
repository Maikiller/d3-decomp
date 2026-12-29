extern char *sub_1402ea9d0(void *);
extern int sub_1405220a0(char *);
extern void sub_1402ee650(void);
int sub_1402ed990(void *p) {
    char *obj = sub_1402ea9d0(p);
    if (!obj || !sub_1405220a0(obj + 0x98)) return 0;
    sub_1402ee650();
    return 1;
}
