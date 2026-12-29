typedef unsigned __int64 u64;
extern "C" { extern char g_1410b49a0[], g_14108b940[]; extern char *g_14178f6d8; void sub_140af7270(void *, const void *); void *sub_140175460(u64); }
struct sub_1402ae450 { char b[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450 { sub_140ad10f0(int, const char *, int); sub_140ad10f0 &sub_140ad1360(const char *); };
struct LogFinisher { void sub_140ad1230(sub_140ad10f0 &); };
static inline bool has_bit(const char *bits, int i) { return (((const unsigned int *)bits)[i / 32] & (1u << (i % 32))) != 0; }
extern "C" void sub_14079bd50(char *self, const char &from)
{
    !(&from == self) ? (void)0 : LogFinisher().sub_140ad1230(sub_140ad10f0(3, g_1410b49a0, 0x641b).sub_140ad1360(g_14108b940));
    if (*(const int *)(&from + 0x10) & 0xff) {
        if (has_bit(&from + 0x10, 0)) {
            u64 v = *(const u64 *)(&from + 0x18);
            *(int *)(self + 0x10) |= 0x1;
            *(u64 *)(self + 0x18) = v;
        }
        if (has_bit(&from + 0x10, 1)) {
            int v = *(const int *)(&from + 0x20);
            *(int *)(self + 0x10) |= 0x2;
            *(int *)(self + 0x20) = v;
        }
        if (has_bit(&from + 0x10, 2)) {
            int v = *(const int *)(&from + 0x24);
            *(int *)(self + 0x10) |= 0x4;
            *(int *)(self + 0x24) = v;
        }
    }
    sub_140af7270(self + 0x8, &from + 0x8);
}
