extern void sub_140af8770(void *, unsigned);
extern void sub_140af8530(void *, int);

void sub_140af92b0(unsigned tag, int value, void *stream) {
    sub_140af8770(stream, (tag << 3) | 5);
    sub_140af8530(stream, value);
}
