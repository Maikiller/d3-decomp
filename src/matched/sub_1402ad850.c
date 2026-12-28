// flags: /O2 /GS- /TP
extern "C" {
void c1(void*,void*,void*); void** sub_1402ad850(void** r,void* a,void** b){ *r=a; c1(r+2,*b,b+1); return r; }
}
