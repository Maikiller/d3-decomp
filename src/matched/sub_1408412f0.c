extern int sub_140113ee0(void *, int);
extern int sub_140841800(void);
int sub_1408412f0(void *p) {
    if (p) {
        if (!sub_140113ee0(p, 2)) return sub_140841800() != 0;
        return 1;
    }
    return 0;
}
