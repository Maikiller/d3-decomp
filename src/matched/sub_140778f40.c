extern int sub_1406eca20(void);
extern char *sub_1402615b0(int);
char *sub_140778f40(int id) {
    if (sub_1406eca20()) {
        char *p = sub_1402615b0(id);
        if (p) return p + 0x8;
    }
    return 0;
}
