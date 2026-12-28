// funclet de unwind EH de 38B: a funcao casada e o dtor$0 gerado dentro de u140fa50f0::f (.text$x), nao o pai
// flags: /O2 /TP /GS- /EHsc
void g0(); void esc(void*); void use(int); void a5(long long,long long,long long,long long,long long); void a6(long long,long long,long long,long long,long long,long long); void a7(long long,long long,long long,long long,long long,long long,long long); void a8(long long,long long,long long,long long,long long,long long,long long,long long); void a9(long long,long long,long long,long long,long long,long long,long long,long long,long long); void a10(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long); void a11(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long); void a12(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long); void a13(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long); void a14(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long); void a15(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long); void a16(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long); 
namespace u140fa50f0 {
struct S { char b[8]; S(); ~S(); };
struct R { char b[8]; R(); R(const R&); ~R(); };
int gi(const S&);
void f(int c0,int c1) { char pad[4]; esc(pad); c0 ? gi(S()) : 0; c1 ? gi(S()) : 0; g0(); }
}
