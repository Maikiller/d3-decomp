// sub_140c145b0
void sub_140c15400(void*);
struct G{void**p;bool f;};
extern "C" void sub_140c145b0(G*g) noexcept { if(g->f) sub_140c15400(*g->p); }
