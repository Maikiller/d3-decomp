extern char *sub_14036fb10(void);
extern void sub_1404a0130(void *,int);
void sub_14037fb30(char *p) {
    sub_1404a0130(*(void **)(sub_14036fb10() + 0x20), *(int *)(p + 0x1f8));
    *(int *)(p + 0x1f8) = 0;
}
