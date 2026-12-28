// flags: /O2 /GS- /TP
extern "C" {
void* c1(unsigned long long,int,void*,int); void** sub_140175b80(void** r,unsigned n){ *r=c1(n,4,0,0); return r; }
}
