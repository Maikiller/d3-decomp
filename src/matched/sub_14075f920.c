// flags: /O2 /GS- /TP
extern "C" {
int c1(char*); int c2(int); int sub_14075f920(char* p){ int r=c1(p); if(!r) return r; return c2(*(int*)(p+180)); }
}
