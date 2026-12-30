extern "C" { extern char g_14111bb30[], g_14108b940[]; void sub_140af7270(void *, const void *); void sub_1408d6af0(void *, const void *); }
struct sub_1402ae450 { char b[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450 { sub_140ad10f0(int, const char *, int); sub_140ad10f0 &sub_140ad1360(const char *); };
struct LogFinisher { void sub_140ad1230(sub_140ad10f0 &); };
static inline bool has_bit(const char *bits, int i) { return (((const unsigned int *)bits)[i / 32] & (1u << (i % 32))) != 0; }
extern "C" void sub_1408db8c0(char *self, const char &from)
{
    !(&from == self) ? (void)0 : LogFinisher().sub_140ad1230(sub_140ad10f0(3, g_14111bb30, 0x1248).sub_140ad1360(g_14108b940));
    sub_1408d6af0(self + 0x18, &from + 0x18);
    if (*(const unsigned *)(&from + 0x10) & 0x1fe) {
        if (has_bit(&from + 0x10, 1)) {
            int v = *(const int *)(&from + 0x30);
            *(int *)(self + 0x10) |= 0x2;
            *(int *)(self + 0x30) = v;
        }
        if (has_bit(&from + 0x10, 2)) {
            int v = *(const int *)(&from + 0x34);
            *(int *)(self + 0x10) |= 0x4;
            *(int *)(self + 0x34) = v;
        }
    }
    sub_140af7270(self + 0x8, &from + 0x8);
}
