extern void *sub_140197cc0(void *);
extern int sub_1402689f0(void *);
extern int sub_140268a00(void *);
extern char *g_1416c5ce0;
void sub_140482e00(void *p) {
    if (sub_1402689f0(sub_140197cc0(p)) != -1)
        *(int *)(g_1416c5ce0+8) = sub_140268a00(sub_140197cc0(p));
}
