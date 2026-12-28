extern "C" char g_141124ad8;
extern "C" void sub_140911760(void *);
struct sub_140910ac0 { void *table; ~sub_140910ac0(); };
struct sub_14090fb50 { char d[8]; ~sub_14090fb50(); };
struct Child { sub_14090fb50 m; };
struct Owner : sub_140910ac0 { Child field; ~Owner(); };
Owner::~Owner() {
    table = &g_141124ad8;
    sub_140911760(this);
}
void sub_14090faa0(Owner *p) { p->~Owner(); }
