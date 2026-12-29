#include <emmintrin.h>
extern "C" {
char sub_14010fcf0(const char *, const char *);
void sub_14012b7a0(void *, const char *, unsigned __int64);
void sub_1401211a0(void *, void *);
void sub_140175be0(void *, int, const char *, int, const char *);
extern const char g_140fc6ead[];
}
extern "C" unsigned __int64 strlen(const char *);
#pragma intrinsic(strlen)
struct Text {
    char buf[0x10];
    unsigned __int64 len, capacity;
    Text(const char *s) {
        _mm_storeu_ps((float *)buf, _mm_setzero_ps());
        _mm_storeu_si128((__m128i *)&len, _mm_setzero_si128());
        sub_14012b7a0(this, s, strlen(s));
    }
    ~Text() {
        if (capacity > 0xf)
            sub_140175be0(*(char **)buf, 0, g_140fc6ead, 0, g_140fc6ead);
        _mm_storeu_si128((__m128i *)&len, _mm_set_epi64x(0xf, 0));
        buf[0] = 0;
    }
};
extern "C" bool sub_140137160(char *p, const char *key, const char *value)
{
    if (sub_14010fcf0(key, "value")) {
        Text text(value);
        sub_1401211a0(p + 0x28, &text);
        return true;
    }
    return false;
}
