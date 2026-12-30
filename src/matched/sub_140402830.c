extern void *sub_1401c4cc0(void);
extern int sub_14052ca10(void *);
extern char *g_14167da58;
extern void sub_14052e700(void);
extern void sub_14052e5b0(int);
void sub_140402830(void) {
    if (sub_14052ca10(sub_1401c4cc0())) {
        *(int *)(g_14167da58 + 0x18) = 1;
        sub_14052e700();
        sub_14052e5b0(0x78);
    }
}
