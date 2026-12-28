struct LogMessage {
    char storage[0x40];
    LogMessage(int level, const char *file, int line);
    ~LogMessage();
    LogMessage &sub_140ad1360(const char *s);
};
struct LogFinisher { void sub_140ad1230(LogMessage &m); };
extern "C" void *sub_140175460(unsigned __int64);
extern "C" void sub_140175be0(void *);
inline void *operator new(unsigned __int64 n) { return sub_140175460(n); }
inline void operator delete(void *p) { sub_140175be0(p); }
struct sub_1407481c0 { char d[0x30]; sub_1407481c0(); void sub_14074bcf0(const sub_1407481c0 &from); };
extern "C" char *g_14175fc58;
extern "C" void sub_140af7270(void *, const void *);

void sub_14074c320(char *self, const char *from)
{
    !(from == self) ? (void)0 : LogFinisher().sub_140ad1230(LogMessage(3, "D:\\BuildServer-Dev\\1\\work\\code\\branches\\2_8_0\\X\\Common\\Protobuf\\Items.pb.cc", 0x1172).sub_140ad1360("CHECK failed: (&from) != (this): "));
    if (*(const unsigned *)(from + 0x10) & 0xff) {
        if (*(const unsigned *)(from + 0x10) & 0x1) {
            *(int *)(self + 0x10) |= 0x1;
            sub_1407481c0 *m = *(sub_1407481c0 **)(self + 0x18);
            if (!m) {
                m = new sub_1407481c0;
                *(sub_1407481c0 **)(self + 0x18) = m;
            }
            const sub_1407481c0 *src = *(sub_1407481c0 *const *)(from + 0x18);
            m->sub_14074bcf0(src ? *src : **(sub_1407481c0 **)(g_14175fc58 + 0x18));
        }
    }
    sub_140af7270(self + 0x8, from + 0x8);
}
