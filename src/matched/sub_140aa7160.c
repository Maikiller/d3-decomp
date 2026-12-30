typedef void (*Callback)(char *, int, int);
extern "C" void sub_1404badf0(void *) throw();
struct Handle { void *value; ~Handle() { if (value) sub_1404badf0(value); } };
struct sub_140aa7160 { __int64 header; Handle handle; ~sub_140aa7160(); };
sub_140aa7160::~sub_140aa7160() {
    Callback f = **(Callback **)((char *)this + 0x18);
    f((char *)this + 0x20, 0, 0);
}
