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
    String(const char *s) {
        length = 0;
        data = buffer;
        capacity = 0xf;
        local = 1;
        *data = 0;
        sub_140176e10(0x24);
        memcpy(data, s, 0x24);
        data[0x24] = 0;
        length = 0x24;
    }
};
struct Message { String sub_140aa3a90(); };
String Message::sub_140aa3a90() {
    return String("Blizzard.Telemetry.Envelope.FlowInfo");
}
