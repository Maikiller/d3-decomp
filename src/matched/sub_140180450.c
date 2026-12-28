// flags: /O2 /GS- /TP
extern "C" {
void c1(void*,int); void c2(void*,int); void sub_140180450(void* a,int b){ c1(a,b); c2(a,b); }
}
