struct sub_1401eaed0 {
    sub_1401eaed0();
    ~sub_1401eaed0();
};
extern char g_14105ca88[];
extern "C" void sub_14050dd30(void *, void *, void *, void *);
struct sub_14050d460 : sub_1401eaed0 {
    void *table;
    sub_14050d460(void *, void *, void *);
};
sub_14050d460::sub_14050d460(void *a, void *b, void *c) {
    *(void *volatile *)this = g_14105ca88;
    sub_14050dd30(this, a, b, c);
}
