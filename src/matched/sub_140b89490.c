extern char *sub_140b88180(void *);

char *sub_140b89490(char *p) {
    char *entry = sub_140b88180(p + 0x110);
    return entry ? entry + 0x10 : 0;
}
