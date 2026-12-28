struct E { ~E() noexcept(false); char p[0x20]; };
struct R { void *a; void (*fn)(void *); char b[8]; char c[8]; };
int F1(char *p);
void Free(void *p);
struct __declspec(code_seg(".x")) X {
    E e;
    R *r;
    __declspec(code_seg(".text$mn")) virtual ~X();
};
X::~X()
{
    if (r) {
        if (!F1((char *)r + 0x10)) {
            R *q = r;
            void (*f)(void *) = q->fn;
            f((char *)q + 0x18);
            Free(q);
        }
        r = 0;
    }
}
