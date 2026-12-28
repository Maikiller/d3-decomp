// flags: /O2 /GS- /TP
extern "C" {
void c1(void*,void*); void sub_140d72cd0(long long* p){ c1((void*)p[6],(void*)p[0]); *(int*)(p+1)=0; p[0]=0; p[5]=0; }
}
