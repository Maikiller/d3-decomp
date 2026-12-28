#include <new>
struct sub_14017cec0{ char c[0x28]; sub_14017cec0(const sub_14017cec0&); ~sub_14017cec0(); };
struct Pr{ sub_14017cec0 a; sub_14017cec0 b; };
Pr* sub_14017ce60(Pr* f, Pr* l, Pr* d){ for(; f!=l; ++d, ++f) ::new((void*)d) Pr(*f); return d; }
