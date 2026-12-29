char *sub_140c49d30(char *, unsigned __int64 *, int);
char *sub_140c340a0(char *p, unsigned __int64 key) {
    if (key != -1) {
        return sub_140c49d30(p, &key, 0x8);
    }
    return 0;
}
