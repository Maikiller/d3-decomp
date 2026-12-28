// flags: /O2 /GS- /TP
extern "C" {
void c1(char*); void c2(char*); void sub_1404f1050(char* p){ c1(p+0x68); c1(p+0x30); c2(p); }
}
