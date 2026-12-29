struct Base { Base(void *); ~Base(); };
struct sub_140b92c90 : Base { sub_140b92c90(void *, int); };
extern void sub_140b959b0(void *, int);
sub_140b92c90::sub_140b92c90(void *src, int n) : Base(src) {
    sub_140b959b0(this, n);
}
