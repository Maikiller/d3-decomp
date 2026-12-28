struct M { char p[0x20]; };
void Clear(M *m) throw();
struct P { virtual void f(int n); };
struct Base { virtual ~Base() noexcept(false); char p[0xaf0]; };
struct __declspec(code_seg(".x")) D : Base { M a; M b; char g[0x40]; P *q; __declspec(code_seg(".text$mn")) virtual ~D(); };
D::~D()
{
    Clear(&b);
    Clear(&a);
    if (q) q->f(5);
    q = 0;
}
