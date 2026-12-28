// flags: /O2 /GS- /TP
extern "C" {
void c1(void*); void sub_1403c7540(long long* p){ if(p[3]>=0){ c1((void*)p[1]); p[1]=0; } }
}
