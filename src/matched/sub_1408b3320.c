extern char *sub_1408b3a20(int);
char **sub_1408b3320(char **out, char *p, int i) {
    out[0] = 0;
    out[1] = 0;
    char *entry = *(char **)(p + 0x18) + (__int64)i * 0xd0;
    out[0] = entry;
    out[1] = sub_1408b3a20(*(int *)(entry + 0x80));
    return out;
}
