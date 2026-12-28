extern bool sub_140138440(void *), sub_14011b690(void *, void *);
bool f(void **a, void **b) {
    if (sub_140138440(b[1])) return true;
    return sub_14011b690(*a, b);
}
