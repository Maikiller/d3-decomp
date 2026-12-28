// sub_140c16000
void sub_140c169b0(void*,void*);
struct G{void*a;void**b;};
extern "C" void sub_140c16000(G*g) noexcept { sub_140c169b0(g->a,*g->b); }
