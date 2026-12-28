typedef unsigned __int64 U;
void *operator new(U) noexcept;
struct String {
    char *ptr;
    U length, capacity;
    char local[0x10];
    String() {
        length = 0;
        ptr = local;
        capacity = (capacity & 0x800000000000000fULL) | 0xf;
        capacity |= 0x8000000000000000ULL;
        *ptr = 0;
    }
};
extern String *g_14180aec8;
void sub_14017b950(String *, const char *, U);
extern "C" void *sub_140c743c2(void *, long, void *, void *, int);
extern "C" char g_1410b49a0[];
struct sub_1402ae450 { char b[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450 { sub_140ad10f0(int, const char *, int); sub_140ad10f0 &sub_140ad1360(const char *); };
struct LogFinisher { void sub_140ad1230(sub_140ad10f0 &); };
static inline bool has_bit(const char *bits, int i) { return (((const unsigned int *)bits)[i / 32] & (1u << (i % 32))) != 0; }
extern "C" void sub_140af7270(void *, const void *);
void sub_1407a1210(char *self, const char &from)
{
    !(&from == self) ? (void)0 : LogFinisher().sub_140ad1230(sub_140ad10f0(0x3, g_1410b49a0, 0x8f26).sub_140ad1360("CHECK failed: (&from) != (this): "));
    if (*(const int *)(&from + 0x10) & 0xff) {
        if (has_bit(&from + 0x10, 0)) {
            const String *s = *(String *const *)(&from + 0x18);
            *(int *)(self + 0x10) |= 0x1;
            String *&str = *(String **)(self + 0x18);
            if (str == g_14180aec8)
                str = new String;
            if (str != s)
                sub_14017b950(str, s->ptr, s->length);
        }
    }
    sub_140af7270(self + 0x8, &from + 0x8);
}
