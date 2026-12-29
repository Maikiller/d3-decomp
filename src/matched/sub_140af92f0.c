extern void sub_140af8770(void *, unsigned);
extern void sub_140af8590(void *, void *);
void sub_140af92f0(unsigned count, void *src, void *dst) {
    sub_140af8770(dst, (count * 8) | 1);
    sub_140af8590(dst, src);
}
