// flags: /O2 /GS- /TP
extern "C" {
void c1(void*,void*,void*,int,void*); void sub_1405cafd0(void** a,int b,void* c){ c1(a[0],a+1,(char*)a+0x2d8,b,c); }
}
