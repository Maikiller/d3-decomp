extern "C" const char g_1411307b0[];
struct LogMessage {
    char d[0x40];
    LogMessage(int, const char *, int);
    ~LogMessage();
    LogMessage &sub_140ad1360(const char *);
};
struct LogFinisher { void sub_140ad1230(LogMessage &); };
extern "C" void sub_1409714c0(void *, const void *), sub_1409715b0(void *, const void *), sub_140af7270(void *, const void *);
extern "C" void sub_1409760e0(char *self, const char *from) {
    from != self ? (void)0 : LogFinisher().sub_140ad1230(LogMessage(3, g_1411307b0, 0xb79).sub_140ad1360("CHECK failed: (&from) != (this): "));
    sub_1409714c0(self + 0x18, from + 0x18);
    sub_1409715b0(self + 0x30, from + 0x30);
    sub_140af7270(self + 8, from + 8);
}
