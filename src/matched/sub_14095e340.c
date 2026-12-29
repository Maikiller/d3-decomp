typedef unsigned __int64 u64;
extern "C" { extern char g_14112cd50[], g_14108b940[]; extern char *g_14178f6d8; void sub_140af7270(void *, const void *); void *sub_140175460(u64); void sub_140608bb0(void *, const void *); void sub_140adca90(void *, const void *); }
struct sub_1402ae450 { char b[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450 { sub_140ad10f0(int, const char *, int); sub_140ad10f0 &sub_140ad1360(const char *); };
struct LogFinisher { void sub_140ad1230(sub_140ad10f0 &); };
static inline bool has_bit(const char *bits, int i) { return (((const unsigned int *)bits)[i / 32] & (1u << (i % 32))) != 0; }
extern "C" void sub_14095e340(char *self, const char &from)
{
    !(&from == self) ? (void)0 : LogFinisher().sub_140ad1230(sub_140ad10f0(3, g_14112cd50, 0x244).sub_140ad1360(g_14108b940));
    sub_140608bb0(self + 0x38, &from + 0x38);
    sub_140adca90(self + 0x8, &from + 0x8);
    sub_140af7270(self + 0x28, &from + 0x28);
}
