// flags: /O2 /GS- /TP
extern "C" {
void c1(void*,void*,void*,int*,void*); void sub_140540640(void* a,void* b,int c,void* d,void* e){ c1(e,a,b,&c,d); }
}
