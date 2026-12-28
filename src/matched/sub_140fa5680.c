// 38-byte EH unwind funclet: the matched function is the dtor$5 generated inside u140fa5680::f (.text$x), not the parent
// flags: /O2 /TP /GS- /EHsc
void g0(); void esc(void*); void use(int); void v0(const void*); void a1(long long); void a2(long long,long long); void a3(long long,long long,long long); void a4(long long,long long,long long,long long); void a5(long long,long long,long long,long long,long long); void a6(long long,long long,long long,long long,long long,long long); void a7(long long,long long,long long,long long,long long,long long,long long); void a8(long long,long long,long long,long long,long long,long long,long long,long long); void a9(long long,long long,long long,long long,long long,long long,long long,long long,long long); void a10(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long); void a11(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long); void a12(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long); void a13(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long); void a14(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long); void a15(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long); void a16(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long); 
namespace u140fa5680 {
struct V { long long a[2]; };
struct R { V v; bool c; R(const V& x) : v(x), c(true) {} R():c(false){} ~R(); };
struct Q { char b[8]; Q(); Q(const Q&); ~Q(); };
struct S { char b[8]; S(); ~S(); int f(); };
struct P2 { int i; P2():i(0){} ~P2() noexcept(false) { if(i) g0(); } };
struct T { char b[8]; T(){} ~T() noexcept(false) {} };
int gi(const S&); int gt(const T&); void vs(S); void vq(Q); Q mq(); S ms();
Q f(int c0,int c1,int c2,int c3,int c4,int c5,int c6,int c7,const V& y) { char pad[96]; esc(pad); use(c0 ? ms().f() : 0); use(c1 ? ms().f() : 0); c2 ? vs(S()) : (void)0; c3 ? gi(S()) : 0; use(c4 ? ms().f() : 0); use(c5 ? ms().f() : 0); c6 ? vq(mq()) : (void)0; use(c7 ? ms().f() : 0); P2 p0; Q r; g0(); return r; }
}
