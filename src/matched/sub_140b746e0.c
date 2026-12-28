// flags: /O2 /GS- /TP
extern "C" {
void c1(void(*)(),int); void d1(); extern char g; void sub_140b746e0(){ if(!g){ c1(d1,0); g=1; } }
}
