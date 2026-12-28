// flags: /O2 /GS- /TP
extern "C" {
int c1(); void c2(); void* c3(); void c4(void*); void sub_14031cf10(){ if(c1()){ c2(); c4(c3()); } }
}
