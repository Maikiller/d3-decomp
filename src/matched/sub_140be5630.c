void sub_140be2770(void *, void **);
void sub_140be5630(void ***p) {
    void **node = *p;
    if (node) {
        sub_140be2770(*node, node);
        *p = 0;
    }
}
