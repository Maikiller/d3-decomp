struct LogMessage {
    char storage[0x40];
    LogMessage(int level, const char *file, int line);
    ~LogMessage();
    LogMessage &sub_140ad1360(const char *s);
};
struct LogFinisher { void operator=(LogMessage &m); };
extern "C" void sub_140b013c0(const void *, void *);

void sub_140ac1730(char *self, const char &from)
{
    (&from != self) ? (void)0 : LogFinisher() = LogMessage(3, "D:\\BuildServer-Dev\\1\\work\\code\\branches\\2_8_0\\build\\gen\\telemetry-sdk-cpp\\proto\\telemetry_extension_identifier.pb.cc", 0x268).sub_140ad1360("CHECK failed: (&from) != (this): ");
    sub_140b013c0(&from, self);
}
