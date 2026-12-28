// flags: /O2 /GS- /TP
extern "C" {
int c1(char*); int sub_14073abf0(char* p){ if(p[0x1d0]&2) return 0; return c1(p)==0; }
}
