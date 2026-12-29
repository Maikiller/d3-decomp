struct sub_1402ae450 { char data[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450 {
    sub_140ad10f0(int, const char *, int);
    sub_140ad10f0 &sub_140ad1360(const char *);
};
struct LogFinisher { void sub_140ad1230(sub_140ad10f0 &); };
extern char g_1410b49a0[];
extern "C" void sub_140af7270(char *, char *);
inline bool has(unsigned bits, int i) {
    return (bits & (1u << (i % 32))) != 0;
}
void sub_1407a66f0(char *p, char *src) {
    src == p ? LogFinisher().sub_140ad1230(sub_140ad10f0(3, g_1410b49a0, 0x3e2c).sub_140ad1360("CHECK failed: (&from) != (this): ")) : (void)0;
    if (*(unsigned *)(src + 0x10) & 0xff) {
        if (*(unsigned *)(src + 0x10) & 1) {
            __int64 value = *(__int64 *)(src + 0x18);
            *(unsigned *)(p + 0x10) |= 1;
            *(__int64 *)(p + 0x18) = value;
        }
        if (has(*(unsigned *)(src + 0x10), 1)) {
            unsigned char value = *(unsigned char *)(src + 0x20);
            *(unsigned *)(p + 0x10) |= 2;
            *(unsigned char *)(p + 0x20) = value;
        }
        if (has(*(unsigned *)(src + 0x10), 2)) {
            unsigned char value = *(unsigned char *)(src + 0x21);
            *(unsigned *)(p + 0x10) |= 4;
            *(unsigned char *)(p + 0x21) = value;
        }
    }
    sub_140af7270(p + 0x8, src + 0x8);
}
