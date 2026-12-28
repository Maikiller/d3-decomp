// flags: /O2 /GS- /TP
extern "C" {
int c1(); int c2(void*); extern int g; int sub_14073df50(){ if(c1()) return c2(&g); return 0x7fffffff; }
}
