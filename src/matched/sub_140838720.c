int sub_140838760(void *);
void *sub_140838e80(int);
int sub_140838720(char *p) {
    if (!sub_140838760(p)) {
        int result = sub_140838e80(*(int *)(p + 0x4)) != 0;
        return result;
    }
    return 0;
}
