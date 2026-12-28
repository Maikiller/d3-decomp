extern "C" const char g_140fc6ead[];
extern "C" void sub_140175be0(void *, int, const char *, int, const char *);
struct Text {
    char data[0x20];
    ~Text() noexcept(false) {
        if (*(unsigned __int64 *)(data + 0x18) > 0xf)
            sub_140175be0(*(void **)data, 0, g_140fc6ead, 0, g_140fc6ead);
        *(__int64 *)(data + 0x10) = 0;
        *(__int64 *)(data + 0x18) = 0xf;
        data[0] = 0;
    }
};
struct Object {
    Text value;
    virtual ~Object() noexcept(false) {}
};

extern "C" void sub_14012fac0(Object *p) {
    p->Object::~Object();
}
