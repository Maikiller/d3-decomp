extern unsigned char sub_1403c60a0(int);
extern int sub_1403adca0(int, int, int);
int sub_1403d6100(char *p) {
    if (sub_1403c60a0(*(int *)(p + 0xb8)))
        return sub_1403adca0(*(int *)(p + 0xbc), 1, 0);
    return -1;
}
