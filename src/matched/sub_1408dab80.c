struct LogMessage {
    char storage[0x40];
    LogMessage(int level, const char *file, int line);
    ~LogMessage();
    LogMessage &sub_140ad1360(const char *s);
};
struct LogFinisher { void operator=(LogMessage &m); };
extern "C" void sub_1408d6820(void *, const void *);
extern "C" void sub_140af7270(void *, const void *);

void sub_1408dab80(char *self, const char &from)
{
    (&from != self) ? (void)0 : LogFinisher() = LogMessage(3, "D:\\BuildServer-Dev\\1\\work\\code\\branches\\2_8_0\\X\\Common\\Protobuf\\CS.pb.cc", 0x1652).sub_140ad1360("CHECK failed: (&from) != (this): ");
    sub_1408d6820(self + 0x18, &from + 0x18);
    sub_140af7270(self + 0x8, &from + 0x8);
}
