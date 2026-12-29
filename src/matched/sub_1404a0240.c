extern "C" const char g_1410589c0[];
extern "C" void sub_14017dac0(void *, const char *);
extern "C" void sub_14017da80(void *, const void *);
struct String {
    char d[0x20];
    String(const char *c) { sub_14017dac0(this, c); }
    String(const String &s) { sub_14017da80(this, &s); }
    ~String();
};
struct Selection { String sub_1404a0240(); };
String Selection::sub_1404a0240()
{
    char *rid = *(char **)((char *)this + 0x130);
    if (!rid) return String(g_1410589c0);
    return String(*(String *)(rid + 0x40));
}
