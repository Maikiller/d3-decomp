struct Value { char data[0x300]; ~Value() noexcept(false); };
extern "C" void sub_14017db80(void *);
extern "C" void sub_140175be0(void *);
extern "C" void sub_14020b7b0(void *);

Value::~Value() noexcept(false)
{
    char *p = data;
    sub_14017db80(p + 0x70);
    if (*(__int64 *)(p + 0x30) >= 0) sub_140175be0(*(void **)(p + 0x20));
    sub_14020b7b0(p);
}
