struct sub_1401eaed0 {
    sub_1401eaed0();
    ~sub_1401eaed0();
};
extern char g_14106c4d8[];
extern "C" void sub_1405d8b40(void *, void *, void *, void *);
struct sub_1405d8890 : sub_1401eaed0 {
    void *table;
    sub_1405d8890(void *, void *, void *);
};
sub_1405d8890::sub_1405d8890(void *a, void *b, void *c) {
    *(void *volatile *)this = g_14106c4d8;
    sub_1405d8b40(this, a, b, c);
}
