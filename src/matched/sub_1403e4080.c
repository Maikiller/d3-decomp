extern void *sub_14017dce0(char *);
extern int sub_140eb49c0(void *, void *);
int sub_1403e4080(char *a, char *b) {
    void *right = sub_14017dce0(b + 0x18);
    void *left = sub_14017dce0(a + 0x18);
    return sub_140eb49c0(left, right);
}
