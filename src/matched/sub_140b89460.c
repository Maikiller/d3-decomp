extern char *sub_140b881e0(void *);

char *sub_140b89460(char *p) {
    char *entry = sub_140b881e0(p + 0x148);
    return entry ? entry + 0x10 : 0;
}
