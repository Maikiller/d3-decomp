// flags: /O2 /GS- /TP
extern "C" {
void* c1(); void c2(void*); int c3(); void c4(); void sub_140321b50(){ c2(c1()); if(!c3()) c4(); }
}
