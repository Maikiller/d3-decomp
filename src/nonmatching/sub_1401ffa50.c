struct Value { char data[0x300]; ~Value() noexcept(false); };
extern "C" void sub_14017db80(void *);
extern "C" char g_140fe6110;

Value::~Value() noexcept(false)
{
    char *p = data;
    p += 0x98;
    *(void **)p = &g_140fe6110;
    sub_14017db80(p + 0x38);
    sub_14017db80(p + 24);
}
