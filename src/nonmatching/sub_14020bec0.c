struct Value { char data[0x300]; ~Value() noexcept(false); };
extern "C" void sub_14017db80(void *);

Value::~Value() noexcept(false)
{
    char *p = data;
    sub_14017db80(p + 0x58);
    sub_14017db80(p + 0x38);
    sub_14017db80(p + 0x20);
    sub_14017db80(p + 8);
}
