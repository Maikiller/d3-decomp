// 38-byte EH unwind funclet: the matched function is the dtor$0 generated inside u140fb28a0::f (.text$x), not the parent
// flags: /O2 /TP /GS- /EHsc
void g0(); void esc(void*); void use(int); void a5(long long,long long,long long,long long,long long); void a6(long long,long long,long long,long long,long long,long long); void a7(long long,long long,long long,long long,long long,long long,long long); void a8(long long,long long,long long,long long,long long,long long,long long,long long); void a9(long long,long long,long long,long long,long long,long long,long long,long long,long long); void a10(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long); void a11(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long); void a12(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long); void a13(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long); void a14(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long); void a15(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long); void a16(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long); 
namespace u140fb28a0 {
struct S { char b[1]; S(); ~S(); };
struct R { char b[8]; R(); R(const R&); ~R(); };
int gi(const S&);
R f() { char pad[16]; esc(pad); R r; S s0; a5(1,1,1,1,1); g0(); return r; }
}
