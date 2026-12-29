int sub_1406ee510(void);
int sub_1406ee550(void);

int sub_14019f470(char *p) {
    if (sub_1406ee510() || sub_1406ee550())
        return 1;
    return *(int *)(p + 0x4c);
}
