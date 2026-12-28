// flags: /O2 /GS- /TP
extern "C" {
void* c1(long long*,void*,int); void c2(void*,void*); void sub_140742d90(void* a,void* b){ long long t; c2(a,c1(&t,b,0)); }
}
