// flags: /O2 /GS- /TP
extern "C" {
void c1(char*,void*,void*,int,void*,int); void sub_14052a200(char* a,void* b,int c,void* d,int e){ c1(a+616,b,b,c,d,e); }
}
