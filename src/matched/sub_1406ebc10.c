// flags: /O2 /GS- /TP
extern "C" {
void c1(void*,int); void c2(int,int); extern int g; void sub_1406ebc10(){ c1(&g,16); c2(0x5a,1); }
}
