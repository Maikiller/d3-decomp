extern void sub_140af8770(void *, int);
extern void sub_140af88c0(void *, void *);
void sub_140af93d0(int tag, void *value, void *out) {
    sub_140af8770(out, tag * 8);
    sub_140af88c0(out, value);
}
