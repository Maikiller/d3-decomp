// flags: /O2 /GS- /TP
extern "C" {
int c1(void*,int); void c2(); int sub_140372bd0(char* p){ int r=c1(*(void**)(p+0x50),1); if(r) c2(); return r; }
}
