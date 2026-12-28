// flags: /O2 /GS- /TP
extern "C" {
int c1(int); float c2(int,int); float sub_1403c7900(int a){ if(!c1(a)) return 0.0f; return c2(a,0); }
}
