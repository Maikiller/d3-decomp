struct Block { __int64 a, b; };
void sub_1402e9340(struct Block, unsigned char, int, void *, int, int);
void sub_1402e3dd0(char *p, int x, void *a, int y, int z) {
    sub_1402e9340(*(struct Block *)p, p[0x10], x, a, y, z);
}
