extern bool sub_140138530(void *, void *);
extern int sub_140135200(void *, void *);
int f(void *a, void *b) {
    if (!sub_140138530(a, b)) return 1;
    return sub_140135200(a, b);
}
