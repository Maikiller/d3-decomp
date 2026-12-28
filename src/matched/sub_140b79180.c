// flags: /O2 /GS- /TP
extern "C" {
void c1(void*,long long*,int); void sub_140b79180(void* p){ if(p){ long long x=0; c1(p,&x,3); } }
}
