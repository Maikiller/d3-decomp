// flags: /O2 /GS- /TP
extern "C" {
void c1(void*,void*); void sub_140d8f8b0(long long* p,void* a){ c1(a,(void*)p[2]); p[2]=0; *(int*)(p+3)=0; }
}
