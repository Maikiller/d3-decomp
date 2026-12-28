// flags: /O2 /GS- /TP
extern "C" {
void c1(void*,int); void c2(long long*); void sub_14072e8e0(long long* p){ c1((void*)p[0],0); p[0]=0; *(int*)((char*)p+0x14)=0; c2(p); }
}
