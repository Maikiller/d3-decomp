extern int sub_1408ff810(void *, void *);
extern int sub_1408ff790(void *, void *);
extern int sub_1409096e0(void *, void *);
int sub_1408ff750(void *p, void *q) {
    int result = sub_1408ff810(p, q);
    if (!result) result = sub_1408ff790(p, q);
    if (!result) result = sub_1409096e0(p, q);
    return result;
}
