extern bool sub_140157060(void *, void *);
extern bool sub_140157010(void *, void *);
bool f(void *a, void *b, int mode) {
    switch (mode) {
    case 0: return false;
    case 1: return sub_140157060(a, b);
    case 2: return sub_140157010(a, b);
    default: return false;
    }
}
