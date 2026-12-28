typedef void (*Method)(void *, int);
Method **sub_1406ceff0(void *, int);
void sub_1406ced90(void *p, int id) {
    Method **obj = sub_1406ceff0(p, id);
    if (obj)
        (*obj)[5](obj, id);
}
