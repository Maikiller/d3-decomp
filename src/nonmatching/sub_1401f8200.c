struct Value { char data[0x300]; ~Value() noexcept(false); };
extern "C" void sub_1401f80f0(void *);
extern "C" void sub_14017db80(void *);

Value::~Value() noexcept(false)
{
    char *p = data;
    sub_1401f80f0(p + 0x30);
    sub_14017db80(p + 24);
    sub_14017db80(p);
}
