extern "C" { extern char g_1410b49a0[], g_14108b940[]; void sub_140af7270(void *, const void *); }
struct sub_1402ae450 { char b[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450 { sub_140ad10f0(int, const char *, int); sub_140ad10f0 &sub_140ad1360(const char *); };
struct LogFinisher { void sub_140ad1230(sub_140ad10f0 &); };
static inline bool has_bit(const char *bits, int i) { return (((const unsigned int *)bits)[i / 32] & (1u << (i % 32))) != 0; }
extern "C" void sub_1407a1b50(char *self, const char &from)
{
    !(&from == self) ? (void)0 : LogFinisher().sub_140ad1230(sub_140ad10f0(3, g_1410b49a0, 0x8b2b).sub_140ad1360(g_14108b940));
    if (*(const int *)(&from + 0x10) & 0xff) {
        if (has_bit(&from + 0x10, 0)) {
            unsigned __int64 v = *(const unsigned __int64 *)(&from + 0x18);
            *(int *)(self + 0x10) |= 0x1;
            *(unsigned __int64 *)(self + 0x18) = v;
        }
        if (has_bit(&from + 0x10, 1)) {
            bool v = *(const bool *)(&from + 0x20);
            *(int *)(self + 0x10) |= 0x2;
            *(bool *)(self + 0x20) = v;
        }
    }
    sub_140af7270(self + 0x8, &from + 0x8);
}
