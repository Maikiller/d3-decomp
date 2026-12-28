typedef unsigned __int64 u64;
typedef unsigned int u32;
extern "C" void *sub_140175460(u64 n);
struct LogMessage {
    char storage[0x40];
    LogMessage(int level, const char *file, int line);
    ~LogMessage();
    LogMessage &sub_140ad1360(const char *s);
};
struct LogFinisher { void sub_140ad1230(LogMessage &m); void operator=(LogMessage &m); };
extern "C" char g_1410b49a0[];
extern "C" void sub_140af7270(void *, const void *);
extern "C" char *g_14178f708;
inline bool bit1(const char *p) { return (*(const u32 *)(p + 0x10) & 2) != 0; }
struct M {
    static void *operator new(u64 n) { return sub_140175460(n); }
    static void operator delete(void *p);
    char d[0x30];
    M();
    void sub_140724fd0(const M &from);
};

void sub_1407aaa70(char *self, const char &from)
{
    (&from != self) ? (void)0 : LogFinisher() = LogMessage(3, g_1410b49a0, 0x41ea).sub_140ad1360("CHECK failed: (&from) != (this): ");
    u32 has = *(const u32 *)(&from + 0x10);
    if (has & 0xff) {
        if (has & 1) {
            u64 v = *(const u64 *)(&from + 0x18);
            *(u32 *)(self + 0x10) |= 1;
            *(u64 *)(self + 0x18) = v;
        }
        if (bit1(&from)) {
            *(u32 *)(self + 0x10) |= 2;
            M *m = *(M **)(self + 0x20);
            if (!m) *(M **)(self + 0x20) = m = new M;
            const M *o = *(M *const *)(&from + 0x20);
            m->sub_140724fd0(o ? *o : **(M **)(g_14178f708 + 0x20));
        }
    }
    sub_140af7270(self + 0x8, &from + 0x8);
}
