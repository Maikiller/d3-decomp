extern int sub_1407398a0(void);
extern int sub_1407784c0(int);
extern void *sub_140778e40(int);
void *sub_140737860(void) {
    int n = sub_1407398a0();
    if (n == -1) return 0;
    n = sub_1407784c0(n);
    if (n == -1) return 0;
    return sub_140778e40(n);
}
