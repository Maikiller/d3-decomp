struct LogMessage {
    char storage[0x40];
    LogMessage(int level, const char *file, int line);
    ~LogMessage();
    LogMessage &sub_140ad1360(const char *s);
};
struct LogFinisher { void operator=(LogMessage &m); };
static inline bool has_bit(const char *bits, int i) { return (((const unsigned int *)bits)[i / 32] & (1u << (i % 32))) != 0; }
extern "C" void sub_140af7270(void *, const void *);

void sub_140f36130(char *self, const char &from)
{
    (&from != self) ? (void)0 : LogFinisher() = LogMessage(3, "D:\\BuildServer-Dev\\1\\work\\code\\branches\\2_8_0\\build\\package_cache\\bgs-sdk\\6.5.1\\src\\low\\pb\\client\\api\\client\\v2\\session_types.pb.cc", 0xf18).sub_140ad1360("CHECK failed: (&from) != (this): ");
    if (*(const int *)(&from + 0x10) & 0xff) {
        if (has_bit(&from + 0x10, 0)) {
            int v = *(const int *)(&from + 0x18);
            *(int *)(self + 0x10) |= 0x1;
            *(int *)(self + 0x18) = v;
        }
        if (has_bit(&from + 0x10, 1)) {
            int v = *(const int *)(&from + 0x1c);
            *(int *)(self + 0x10) |= 0x2;
            *(int *)(self + 0x1c) = v;
        }
        if (has_bit(&from + 0x10, 2)) {
            int v = *(const int *)(&from + 0x20);
            *(int *)(self + 0x10) |= 0x4;
            *(int *)(self + 0x20) = v;
        }
    }
    sub_140af7270(self + 0x8, &from + 0x8);
}
