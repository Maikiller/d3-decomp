int sub_14019cd20(char *);
char * sub_1401983c0(char *);
int sub_140544380(char * p) {
    char * field = p + 0x98;
    return sub_14019cd20(field) && (*(unsigned char *)(sub_1401983c0(field) + 0x18) & 4);
}
