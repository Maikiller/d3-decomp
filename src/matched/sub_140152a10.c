extern bool sub_140152ae0(void *, void *);
bool f(unsigned *a, unsigned *b) {
    if (*b % a[8]) return false;
    return sub_140152ae0(a, b);
}
