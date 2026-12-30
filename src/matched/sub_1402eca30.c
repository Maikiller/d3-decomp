extern void sub_1402eca80(void);
extern void **sub_14036fb10(void);
extern int sub_140372ce0(void *);
extern char *g_14166ef80;
void sub_1402eca30(int a, int b) {
    if (a == 2 && !b) {
        sub_1402eca80();
        if (sub_140372ce0(*sub_14036fb10()) != -1) *(int *)(g_14166ef80+0x344) = 1;
    }
}
