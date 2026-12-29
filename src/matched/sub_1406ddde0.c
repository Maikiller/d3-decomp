void *sub_1406deb60(void *);
void *sub_1406e4740(void *, int);
int sub_1406ddde0(void *p, int id) {
    void *obj = sub_1406deb60(p);
    if (obj) return sub_1406e4740(obj, id) != 0;
    return 0;
}
