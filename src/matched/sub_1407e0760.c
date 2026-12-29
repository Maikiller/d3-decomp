extern int *sub_14077c580(int *, int, int);
extern int sub_14076e730(void *, int);
int sub_1407e0760(void *p, int id) {
    if (!p) return 0;
    int value;
    return sub_14076e730(p, *sub_14077c580(&value, 0x66, id));
}
