extern bool sub_14015fc50(void *, void *);
extern void sub_1401577e0(void *);
bool f(void *a, void ***b) {
    bool ok = true;
    if (b[1][27]) ok = sub_14015fc50(b[1][27], b[1]);
    sub_1401577e0(b[1]);
    return ok;
}
