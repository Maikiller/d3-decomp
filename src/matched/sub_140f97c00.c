// funclet de unwind EH: destrutor condicional, flag [rbp+0x20] bit 0x40, objeto via lea [rbp+0x40]
// flags: /O2 /TP /GS- /EHsc ; casada = dtor$7 (.text$x) do pai sintetico abaixo
void sink(void*);
int cond();
void use2(int,int);
struct C56{char a[56]; C56(); C56(int); C56(const C56&); ~C56(); int x(); void v(); const char* p();}; void gC56(const C56&); void gvC56(C56); C56 mkC56();
struct L8{long long a[1]; L8(); L8(int); L8(const L8&); ~L8(); int x(); void v(); const char* p();}; void gL8(const L8&); void gvL8(L8); L8 mkL8();
struct L24{long long a[3]; L24(); L24(int); L24(const L24&); ~L24(); int x(); void v(); const char* p();}; void gL24(const L24&); void gvL24(L24); L24 mkL24();
L8 sub_140f97c00(bool c0,bool c1,bool c2,bool c3,const C56& z){ gC56(c0 ? C56(1) : C56(2)); { L24 v = c1 ? mkL24() : L24(); sink(&v); } L8 res; use2(c2 ? L24().x() : 0, cond() ? L24().x() : 0); gvC56(c3 ? C56() : z); return res; }
