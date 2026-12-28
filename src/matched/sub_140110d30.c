// flags: /O2 /GS- /TP
extern "C" {
void c1(void*,void*,void*,void*,void*,int,int); void sub_140110d30(void* a,void* b,void* c,void* d,void* e){ c1(a,b,c,d,e,1,0); }
}
