// sub_140be9ef0 (191 bytes) EXACT flags: /O2 /TP /GS- /EHa
typedef unsigned u32; typedef unsigned long long u64; typedef unsigned char u8; typedef long long i64; typedef unsigned short u16;
struct __declspec(align(8)) F10 { float f[10]; }; struct F4 { float f[4]; };
struct __declspec(code_seg(".x")) U { u64 *p; __forceinline U(U&&o):p(o.p){o.p=0;} ~U(); };
struct S { u64 a,b; U p; u64 c,d,e; F10 m1; u8 g1,g2; u64 h,i; u32 j; F10 m3; F4 m5,m6; S(S&&o); }; S::S(S&&o):a(o.a),b(o.b),p(static_cast<U&&>(o.p)),c(o.c),d(o.d),e(o.e),m1(o.m1),g1(o.g1),g2(o.g2),h(o.h),i(o.i),j(o.j),m3(o.m3),m5(o.m5),m6(o.m6){}
