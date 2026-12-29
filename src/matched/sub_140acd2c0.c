#include <string.h>
struct String {
    char *data;
    size_t length;
    __int64 capacity : 63;
    unsigned __int64 local : 1;
    char buffer[0x10];
    ~String();
    void sub_140176e10(size_t);
    String(const char *s) {
        length = 0;
        data = buffer;
        capacity = 0xf;
        local = 1;
        *data = 0;
        sub_140176e10(0x34);
        memcpy(data, s, 0x34);
        data[0x34] = 0;
        length = 0x34;
    }
};
struct Message { String sub_140acd2c0(); };
String Message::sub_140acd2c0() {
    return String("Blizzard.Telemetry.Standard.Network.UdpQualitySample");
}
