extern int sub_14019f6b0(void *);
extern int sub_1401f2610(void *, int);
extern int sub_1403c0d50(void *, int);
int sub_1403c0de0(char *p) {
    int value = sub_14019f6b0(p+0xa60);
    return sub_1403c0d50(p, sub_1401f2610(p+0xa60, value));
}
