extern char *sub_1404e0990(void);
extern int sub_1401c9800(void);

int sub_1404e0800(void) {
    char *p = sub_1404e0990();
    if (p) {
        int remaining = *(int *)(p + 8) - *(int *)(p + 0xc) - sub_1401c9800();
        return remaining <= 0 ? 0 : remaining;
    }
    return 0;
}
