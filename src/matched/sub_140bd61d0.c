// flags: /O2 /GS- /TP /EHa
struct M{ M(const char*); ~M(); char c; }; struct B{ B(){} ~B(){} }; extern const char s1[]; struct K140bd61d0: B { char p[0x10]; M m; K140bd61d0(); };
K140bd61d0::K140bd61d0():m(s1){}
