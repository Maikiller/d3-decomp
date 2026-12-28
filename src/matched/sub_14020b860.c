struct Value { char data[0x300]; ~Value() noexcept(false); };
extern "C" void sub_14017db80(void *);
extern "C" void sub_14020b7b0(void *);

Value::~Value() noexcept(false)
{
    char *p = data;
    sub_14017db80(p + 0x48);
    sub_14020b7b0(p);
}
