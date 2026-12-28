// flags: /O2 /GS- /TP
extern "C" {
void* c1(void*); void c2(void*,int); void sub_1405c6280(void* a,int b){ void* p=c1(a); if(p) c2(p,b); }
}
