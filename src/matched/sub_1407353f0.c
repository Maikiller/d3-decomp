// flags: /O2 /GS- /TP
extern "C" {
void c1(char*); void c2(char*); void sub_1407353f0(char* p){ c1(p); c1(p+0x90); c2(p); }
}
