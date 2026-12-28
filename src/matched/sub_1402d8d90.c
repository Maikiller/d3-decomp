#include <new>
struct sub_14017da80{ char c[0x18]; sub_14017da80(const sub_14017da80&); ~sub_14017da80(); };
struct Pr{ sub_14017da80 a; sub_14017da80 b; };
Pr* sub_1402d8d90(Pr* f, Pr* l, Pr* d){ for(; f!=l; ++d, ++f) ::new((void*)d) Pr(*f); return d; }
