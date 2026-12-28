// flags: /O2 /GS- /TP
extern "C" {
void c1(void*,void*); void sub_140da2fe0(long long* p,void* a){ c1(a,(void*)p[1]); p[1]=0; p[0]=0; }
}
