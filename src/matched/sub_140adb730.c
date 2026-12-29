struct Record { __int64 fields[4]; };
extern struct Record *sub_140adb850(void *, int);
char sub_140adb730(char *p, int index, struct Record *out) {
    struct Record *value = sub_140adb850(*(void * *)(p + 0x8), index);
    if (!value) return 0;
    *out = *value;
    return 1;
}
