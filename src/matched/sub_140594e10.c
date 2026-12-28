// flags: /O2 /GS- /TP
extern "C" {
void* c1(); void c2(void*,void*); extern void* g; void sub_140594e10(){ void* r=c1(); c2(g,r); g=0; }
}
