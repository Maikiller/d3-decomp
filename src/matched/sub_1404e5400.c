// flags: /O2 /GS- /TP
extern "C" {
void c1(void*); int c2(); void c3(); extern void* g; void sub_1404e5400(){ c1(g); if(c2()) c3(); }
}
