extern int sub_14072fe60(char *, int);
extern int sub_14072f740(char *, int);
int sub_140568f50(char *p) {
    char *item = *(char * *)(p + 0x18);
    if (sub_14072fe60(item, 0x30800)) return sub_14072f740(item, 0x30800);
    return -1;
}
