struct sub_14095a2d0 { ~sub_14095a2d0(); };
struct sub_1409356b0 { char data[0x28]; ~sub_1409356b0(); };
typedef void (*Callback)(void *, int, int);
struct Base {
    void *type;
    Callback *ops;
    char state[0x18];
    ~Base() { (*ops)(state, 0, 0); }
};
struct sub_140e02fc0 : Base {
    sub_1409356b0 first;
    sub_14095a2d0 last;
    ~sub_140e02fc0();
};
sub_140e02fc0::~sub_140e02fc0() {}
