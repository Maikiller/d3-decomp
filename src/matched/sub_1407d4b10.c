int sub_1406e0c70(void);
int sub_1408a6050(void);
char *sub_1407d4b10(char *p) {
    *(int *)(p + 0x28) = sub_1406e0c70();
    *(int *)(p + 0x24) = sub_1408a6050();
    *(int *)(p + 0x20) = 0;
    *(__int64 *)(p + 0x18) = 0;
    *(int *)(p + 0x10) = -1;
    return p;
}
