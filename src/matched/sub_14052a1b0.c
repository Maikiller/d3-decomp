// flags: /O2 /GS- /TP
extern "C" {
void c1(char*,void*,void*,void*,void*,int); void sub_14052a1b0(char* a,void* b,void* c,void* d,int e){ c1(a+0x550,b,b,c,d,e); }
}
