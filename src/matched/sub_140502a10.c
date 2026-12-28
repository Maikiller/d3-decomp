#define X __declspec(code_seg(".x"))
struct X A { virtual ~A(); char p[0xa68]; };
struct M { ~M(); void *q; };
struct X D : A { M m; __declspec(code_seg(".text$mn")) virtual ~D(); };
D::~D() {}
