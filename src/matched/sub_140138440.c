#include <string.h>
#include <intrin.h>
#pragma strict_gs_check(on)
struct Str { union { char buf[16]; char* ptr; }; unsigned __int64 size, cap; };
void str_assign(Str*, const char*, unsigned __int64);
unsigned str_hash(Str*);
void heap_free(void*, int, const char*, int, const char*);
bool ready();
void* mgr();
void* lookup(void*, unsigned*);
extern const char kEmpty[];
struct __declspec(code_seg(".text$zz")) S : Str {
    __forceinline S(const char* s) {
        _mm_storeu_ps((float*)buf, _mm_setzero_ps());
        _mm_storeu_si128((__m128i*)&size, _mm_setzero_si128());
        str_assign(this, s, strlen(s));
    }
    __forceinline ~S() {
        if (cap > 0xf) heap_free(ptr, 0, kEmpty, 0, kEmpty);
        _mm_storeu_si128((__m128i*)&size, _mm_set_epi64x(15, 0));
        *(volatile char*)buf = 0;
    }
};
bool f(const char* name)
{
    if (!ready() || !name) return false;
    unsigned id;
    {
        S s(name);
        id = str_hash(&s);
    }
    return lookup(mgr(), &id) != 0;
}
