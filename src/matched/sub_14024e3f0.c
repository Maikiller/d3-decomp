#include <emmintrin.h>
struct S { char b[0x18]; S(int k); ~S(); const char* c_str(); };
struct T { char b[0x18]; T(); ~T(); const char* c_str(); };
void f14010fb00(char* d, const char* s, unsigned __int64 n);
struct M { char a[0x80]; char b[0x80]; __declspec(align(16)) unsigned long long c[2]; int x10; int x14; unsigned __int64 x18; };
extern "C" const __declspec(align(16)) unsigned long long k14103b000[2];
void f14024d7f0(M* m);
extern "C" void sub_14024e3f0(int k, void* b)
{
    S s(k);
    T t;
    M m;
    const char* p = t.c_str();
    f14010fb00(m.a, s.c_str(), 0x80);
    f14010fb00(m.b, p, 0x80);
    _mm_store_si128((__m128i*)m.c, _mm_load_si128((const __m128i*)k14103b000));
    m.x14 = -1;
    m.x10 = 0;
    m.x18 = (unsigned __int64)b;
    f14024d7f0(&m);
}
