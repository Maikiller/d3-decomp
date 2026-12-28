extern int sub_1407543b0(char *);
extern int sub_14075e230(int, int);
int sub_14075f290(char *p) {
    if (sub_1407543b0(p)) return sub_14075e230(*(int *)(p + 0xb4), 0x2c) != 0;
    return 0;
}
