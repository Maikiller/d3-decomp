// 38-byte EH unwind funclet: the matched function is the dtor$1 generated inside u140fa4510::f (.text$x), not the parent
// flags: /O2 /TP /GS- /EHsc
void g0(); void esc(void*); void use(int); void v0(const void*); void a1(long long); void a2(long long,long long); void a3(long long,long long,long long); void a4(long long,long long,long long,long long); void a5(long long,long long,long long,long long,long long); void a6(long long,long long,long long,long long,long long,long long); void a7(long long,long long,long long,long long,long long,long long,long long); void a8(long long,long long,long long,long long,long long,long long,long long,long long); void a9(long long,long long,long long,long long,long long,long long,long long,long long,long long); void a10(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long); void a11(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long); void a12(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long); void a13(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long); void a14(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long); void a15(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long); void a16(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long); 
namespace u140fa4510 {
struct V { long long a[2]; };
struct R { V v; bool c; R(const V& x) : v(x), c(true) {} R():c(false){} ~R(); };
struct S { char b[4]; S(); ~S(); };
struct P2 { int i; P2():i(0){} ~P2() noexcept(false) { if(i) g0(); } };
struct T { char b[4]; T(){} ~T(); };
int gi(const S&); int gt(const T&);
void f(int c0,int c1,int c2) { char pad[8]; esc(pad); c0 ? v0(&(const S&)S()) : (void)0; c1 ? gt(T()) : 0; c2 ? gt(T()) : 0; }
}
