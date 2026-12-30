char * sub_1405a9a20(void);
char * sub_140197c40(char *);
int sub_14022a020(char *);
extern "C" bool sub_140422f00() {
    char * p = sub_140197c40(sub_1405a9a20());
    return (*(unsigned char *)(p + 0x18) & 4) && !(*(unsigned char *)(p + 0xc58) & 1) && !sub_14022a020(p);
}
