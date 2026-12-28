#define X __declspec(code_seg(".x"))
void Free(void *p, int f);
struct X A { virtual ~A(); char p[0x530]; };
struct X D : A { void *q; __declspec(code_seg(".text$mn")) virtual ~D(); };
D::~D() { Free(q, 0); }
