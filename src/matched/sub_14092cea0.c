extern int sub_14092c450(void);
extern int sub_14092c170(int, int);
void sub_14092cea0(char *p) {
    int value = sub_14092c450();
    if (sub_14092c170(1, value) != 0x3e8) *(int *)(p + 0x2c) = value;
}
