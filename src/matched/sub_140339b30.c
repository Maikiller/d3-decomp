typedef int (*Method)(void *);
extern char *sub_14036fb10(void);
extern void sub_1402a59d0(void), sub_1401959b0(void), sub_140341630(void);
void sub_140339b30(void) {
    Method **obj = *(Method ***)(sub_14036fb10() + 0x20);
    if ((*obj)[9](obj)) {
        sub_1402a59d0();
        sub_1401959b0();
        sub_140341630();
    }
}
