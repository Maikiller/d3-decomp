extern bool sub_140153630(void *, void *);
extern bool sub_140153610(void *, void *);
bool f(void *a, void *b, int mode) {
    switch (mode) {
    case 0: return false;
    case 1: return sub_140153630(a, b);
    case 2: return sub_140153610(a, b);
    default: return false;
    }
}
