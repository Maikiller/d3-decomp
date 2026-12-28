extern void sub_1405866b0(void);
extern int sub_1405866d0(int, char *, void *, void *, void (*)(void));

int sub_1405849b0(void *a, void *b, char *p) {
    return sub_1405866d0(*(int *)(p + 0x58), p, b, a, sub_1405866b0);
}
