extern "C" { extern char g_1411586d0[], g_14108b940[]; void sub_140a4fd90(void *, const void *); }
struct sub_1402ae450 { char b[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450 { sub_140ad10f0(int, const char *, int); sub_140ad10f0 &sub_140ad1360(const char *); };
struct LogFinisher { void sub_140ad1230(sub_140ad10f0 &); };
static inline bool has_bit(const char *bits, int i) { return (((const unsigned int *)bits)[i / 32] & (1u << (i % 32))) != 0; }
extern "C" void sub_140a4ee90(char *self, const char &from)
{
    !(&from == self) ? (void)0 : LogFinisher().sub_140ad1230(sub_140ad10f0(3, g_1411586d0, 0x12b).sub_140ad1360(g_14108b940));
    if (*(const unsigned *)(&from + 0x30) & 0xff) {
        if (has_bit(&from + 0x30, 0)) {
            float v = *(const float *)(&from + 0x38);
            *(int *)(self + 0x30) |= 0x1;
            *(float *)(self + 0x38) = v;
        }
        if (has_bit(&from + 0x30, 1)) {
            float v = *(const float *)(&from + 0x3c);
            *(int *)(self + 0x30) |= 0x2;
            *(float *)(self + 0x3c) = v;
        }
        if (has_bit(&from + 0x30, 2)) {
            float v = *(const float *)(&from + 0x40);
            *(int *)(self + 0x30) |= 0x4;
            *(float *)(self + 0x40) = v;
        }
        if (has_bit(&from + 0x30, 3)) {
            float v = *(const float *)(&from + 0x44);
            *(int *)(self + 0x30) |= 0x8;
            *(float *)(self + 0x44) = v;
        }
    }
    sub_140a4fd90(self + 0x8, &from + 0x8);
}
