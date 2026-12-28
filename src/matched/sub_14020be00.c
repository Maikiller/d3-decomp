struct Value { char data[0x300]; ~Value() noexcept(false); };
extern "C" void sub_14017db80(void *);

Value::~Value() noexcept(false)
{
    char *p = data;
    sub_14017db80(p + 0x70);
    sub_14017db80(p + 0x50);
    sub_14017db80(p + 0x28);
}
