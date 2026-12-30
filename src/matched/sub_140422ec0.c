extern char *sub_1405a9a20(void), *sub_140197c40(char *);
extern int sub_14022a020(char *);
static inline bool check(char *p) {
    if (!(*(unsigned char *)(p + 0x18) & 4)) return false;
    if (!(*(unsigned char *)(p + 0xc58) & 1)) return false;
    return sub_14022a020(p) == 2;
}
bool sub_140422ec0(void) {
    if (check(sub_140197c40(sub_1405a9a20()))) return true;
    return false;
}
