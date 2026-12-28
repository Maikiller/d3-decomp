// flags: /O2 /GS- /TP
extern "C" {
char* c1(); void c2(void*,int); void sub_14058b920(){ char* p=c1(); c2(*(void**)(p+8),0); *(long long*)(p+8)=0; }
}
