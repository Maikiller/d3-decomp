// flags: /O2 /GS- /TP
extern "C" {
int c1(void*); void c2(void*,int); void sub_1403bb4d0(void* p){ int r=c1(p); if(r!=-1) c2(p,r); }
}
