int sub_1402729f0(void *);
int sub_140273d60(int);

int sub_1403e7db0(void *p, int mode) {
    if (mode) {
        int result = sub_1402729f0(p);
        if (result) return result;
        return sub_140273d60(1);
    }
    return sub_140273d60(0);
}
