// flags: /O2 /GS- /TP
extern "C" {
void c1(); void c2(); void** c3(); void c4(void*,int,int); void sub_140339790(){ c1(); c2(); c4(*c3(),8,0); }
}
