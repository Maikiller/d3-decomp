extern char *sub_14036fb10(char *);
extern int sub_1403c04c0(char *);
extern int sub_140214e80(char *);
extern int sub_140214b70(char *);
extern void sub_1402259f0(char *);
void sub_1402285f0(char *p, int kind, void *y) {
    char *z = sub_14036fb10(p);
    if (kind == 0x2) {
        void *o = *(void **)(z + 0x20);
        if ((*(int (**)(void *, void *))(*(char **)o + 0x50))(o, y) && sub_1403c04c0(p) &&
            sub_140214e80(p + 0xd10) && !sub_140214b70(p + 0xd10))
            sub_1402259f0(p);
    }
}
