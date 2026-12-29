extern "C" void sub_1409adf60(void *);
struct Field {
    char value[0xd0];
    Field() { sub_1409adf60(this); }
    ~Field();
};
struct sub_140923a40 {
    int id;
    int reserved;
    Field field;
    void *next;
    sub_140923a40(int);
};
sub_140923a40::sub_140923a40(int n) : id(n), next(0) {}
