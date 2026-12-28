// flags: /O2 /GS- /TP
extern "C" {
void c1(void*,void**,int*,int); void sub_14072fdd0(void* a,void* b,int c){ int z=0; c1(a,&b,&z,c); }
}
