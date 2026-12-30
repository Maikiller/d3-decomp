extern char *sub_14011fc20(void);
extern void sub_14011f8c0(char *, char *);
static __forceinline void read_data(char *data, char *p) {
    sub_14011f8c0(p, data);
}
int sub_1404b5ea0(void) {
    char data[0x28];
    read_data(data, sub_14011fc20());
    return *(int *)(data);
}
