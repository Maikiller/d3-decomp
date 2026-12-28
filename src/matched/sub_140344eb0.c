// flags: /O2 /GS- /TP
extern "C" {
int c1(const char*); extern const char s1[]; int sub_140344eb0(int* p){ return c1(s1)==p[37]; }
}
