#include <string.h>
struct String {
    char *data;
    size_t length;
    __int64 capacity : 63;
    unsigned __int64 local : 1;
    char buffer[0x10];
    ~String();
    void sub_140176e10(size_t);
    __forceinline String(const char *s) {
        length = 0;
        data = buffer;
        capacity = 0xf;
        local = 1;
        *data = 0;
        sub_140176e10(0x3b);
        memcpy(data, s, 0x3b);
        data[0x3b] = 0;
        length = 0x3b;
    }
};
struct Message { String sub_140a4e9f0(); };
String Message::sub_140a4e9f0() {
    return String("Blizzard.Telemetry.Standard.Network.TcpQualitySample.Metric");
}
