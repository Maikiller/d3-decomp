// flags: /O2 /GS- /TP
extern "C" {
void* c1(void*,void*); void c2(void*,void*); void sub_1407d1480(void* a,void* b,void* c,void* d){ c2(a,c1(b,d)); }
}
