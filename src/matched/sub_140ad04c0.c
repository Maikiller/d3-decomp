extern "C" void *memcpy(void *, const void *, unsigned __int64);
#pragma intrinsic(memcpy)
struct String {
    char *data;
    unsigned __int64 length;
    __int64 capacity : 63;
    unsigned __int64 local : 1;
    char buffer[0x10];
        ~String();
    void sub_140176e10(unsigned __int64);
    __forceinline void assign(const char *s, unsigned __int64 n) { sub_140176e10(n); memcpy(data, s, n); data[n] = 0; length = n; }
    __forceinline String(const char *s) { length = 0; data = buffer; capacity = 0xf; local = 1; *data = 0; assign(s, 0x32); }
};
struct Object { String sub_140ad04c0(); };
String Object::sub_140ad04c0() { return String("Blizzard.Telemetry.Internal.FlowControl.CachedRule"); }
