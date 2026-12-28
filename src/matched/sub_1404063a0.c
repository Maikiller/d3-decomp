extern char *sub_1401c4cc0(void);
void sub_1404063a0(int value) {
    char *p = sub_1401c4cc0();
    if (*(int *)(p + 0xb274) != value) {
        *(int *)(p + 0xb274) = value;
        *(int *)(p + 0xe4ac) = 1;
    } else {
        *(int *)(p + 0xb274) = value;
    }
}
