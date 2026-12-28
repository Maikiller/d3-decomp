struct Value { char data[0x300]; ~Value() noexcept(false); };
extern "C" void sub_140175be0(void *);
extern "C" void sub_14017db80(void *);

Value::~Value() noexcept(false)
{
    char *p = data;
    if (*(__int64 *)(p + 0x90) >= 0) sub_140175be0(*(void **)(p + 0x80));
    if (*(__int64 *)(p + 0x68) >= 0) sub_140175be0(*(void **)(p + 0x58));
    sub_14017db80(p + 0x28);
}
