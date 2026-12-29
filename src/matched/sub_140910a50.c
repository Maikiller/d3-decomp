#pragma code_seg(".aux")
extern "C" void sub_140915e20(void *, void *);
struct Field {
    void *p;
    __forceinline ~Field() { sub_140915e20(this, p); }
};
struct sub_1409213e0 { char data[0x28]; ~sub_1409213e0(); };
struct sub_140910a50 : sub_1409213e0 {
    struct Member : Field { __forceinline ~Member() {} } value;
    ~sub_140910a50();
};
#pragma code_seg()
sub_140910a50::~sub_140910a50() {}
