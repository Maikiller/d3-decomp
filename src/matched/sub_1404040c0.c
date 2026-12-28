// flags: /O2 /GS- /TP
extern "C" {
int c1(); void c2(int,int); extern int g1,g2; void sub_1404040c0(){ if(c1()) c2(g1,g2); }
}
