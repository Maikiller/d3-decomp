extern "C" void sub_140180ca0(void *, void *);
struct sub_140c12f70 {
    ~sub_140c12f70();
};
sub_140c12f70::~sub_140c12f70()
{
    void *data = *(void **)((char *)this + 0x128);
    if (data != (char *)this + 0x28)
        sub_140180ca0(*(void **)this, data);
}
