// flags: /O2 /GS- /TP
extern "C" {
int c1(char*); void c2(char*); void sub_1403753f0(char* p){ if(c1(p)!=-1) c2(p+0x60); }
}
