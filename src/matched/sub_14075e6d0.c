extern int sub_1407543b0(void *);
extern int sub_14076e730(void *, int);
int sub_14075e6d0(void *p) {
    int ok = sub_1407543b0(p);
    if (!ok) return ok;
    return sub_14076e730(p, 0xfffff196) > 0;
}
