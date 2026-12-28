struct M{ M(const char*); ~M(); char c; }; struct B{ B(){} ~B(){} }; extern const char s1[]; struct K140bb9300: B { char p[0x18]; M m; K140bb9300(); };
K140bb9300::K140bb9300():m(s1){}
