extern void sub_14047b870(void *, int, int);
extern void sub_1405c5540(void *);
void sub_1405c4a00(char *p, int value) {
    *(int *)(p + 0xa2c) = value;
    sub_14047b870(p + 0x210, 1, 0);
    sub_1405c5540(p);
}
