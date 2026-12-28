static inline bool has_bit(const char *bits, int i) { return (((const unsigned int *)bits)[i / 32] & (1u << (i % 32))) != 0; }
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
struct sub_1408aa960 { char d[0x28]; sub_1408aa960(); void sub_1408ada20(const sub_1408aa960 &from); };
extern "C" char *g_14178f740;
extern "C" void sub_140af7270(void *, const void *);

void sub_14079c7d0(char *self, const char *from)
{
    !(from == self) ? (void)0 : LogFinisher().sub_140ad1230(LogMessage(3, "D:\\BuildServer-Dev\\1\\work\\code\\branches\\2_8_0\\X\\Common\\Protobuf\\GameMessage.pb.cc", 0x4564).sub_140ad1360("CHECK failed: (&from) != (this): "));
    if (*(const unsigned *)(from + 0x10) & 0xff) {
        if (*(const unsigned *)(from + 0x10) & 0x1) {
            *(int *)(self + 0x10) |= 0x1;
            sub_1408aa960 *m = *(sub_1408aa960 **)(self + 0x18);
            if (!m) {
                m = new sub_1408aa960;
                *(sub_1408aa960 **)(self + 0x18) = m;
            }
            const sub_1408aa960 *src = *(sub_1408aa960 *const *)(from + 0x18);
            m->sub_1408ada20(src ? *src : **(sub_1408aa960 **)(g_14178f740 + 0x18));
        }
        if (has_bit(from + 0x10, 1)) {
            int v = *(const int *)(from + 0x20);
            *(int *)(self + 0x10) |= 0x2;
            *(int *)(self + 0x20) = v;
        }
    }
    sub_140af7270(self + 0x8, from + 0x8);
}
