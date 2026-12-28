typedef struct { char c; } Tag;
struct T { char p[0x160]; };
void Destroy(T *a, T *b, Tag t);
void Free(void *p);
struct __declspec(code_seg(".x")) V {
    T *d; unsigned __int64 n; __int64 cap;
    ~V() noexcept(false) { Tag t; T *b = d; Destroy(b, b + n, t); if (cap >= 0) { Free(d); d = 0; } }
};
struct __declspec(code_seg(".x")) X {
    char pad[0xa38];
    V v;
    __declspec(code_seg(".text$mn")) virtual ~X();
};
void F1(X *x);
X::~X() { F1(this); }
