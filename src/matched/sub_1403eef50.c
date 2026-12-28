// flags: /O2 /GS- /TP
extern "C" {
void c1(int); int c2(int); void c3(int,const char*); extern const char s1[]; void sub_1403eef50(){ c1(0); c3(c2(0xf5),s1); }
}
