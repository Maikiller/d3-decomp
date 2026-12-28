struct LogMessage {
    char storage[0x40];
    LogMessage(int level, const char *file, int line);
    ~LogMessage();
    LogMessage &sub_140ad1360(const char *s);
};
struct LogFinisher { void operator=(LogMessage &m); };
extern "C" void sub_14071e3b0(void *, const void *);
extern "C" void sub_140af7270(void *, const void *);

void sub_1407aa490(char *self, const char &from)
{
    (&from != self) ? (void)0 : LogFinisher() = LogMessage(3, "D:\\BuildServer-Dev\\1\\work\\code\\branches\\2_8_0\\X\\Common\\Protobuf\\GameMessage.pb.cc", 0xb69f).sub_140ad1360("CHECK failed: (&from) != (this): ");
    sub_14071e3b0(self + 0x18, &from + 0x18);
    sub_140af7270(self + 0x8, &from + 0x8);
}
