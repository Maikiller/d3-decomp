extern "C" char g_1410892b0[], g_141089318[], g_141137088[];
extern "C" void sub_140ada3b0(void*);
extern "C" void sub_1403ed140(void*);
extern "C" void sub_1409a39f0(void*);
inline void* operator new(size_t, void* p) { return p; }
struct M1 { M1() { sub_140ada3b0(this); } ~M1(); char d[0x20]; };
struct M2 { M2() { sub_1403ed140(this); } ~M2(); char d; };
struct B { void* vt; __forceinline B() { *(void* volatile*)this = g_1410892b0; *(void* volatile*)this = g_141089318; *(void* volatile*)this = g_141137088; } };
struct D : B { M1 a; M2 b; D(); };
D::D() { sub_1409a39f0(this); }
void sub_14099d900(D* p) { new (p) D(); }
