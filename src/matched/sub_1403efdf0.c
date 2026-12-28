// flags: /O2 /GS- /TP
extern "C" {
void c1(void*); void sub_1403efdf0(void** p){ c1(p[0]); c1(p[1]); c1(p[2]); }
}
