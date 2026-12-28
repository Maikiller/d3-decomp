// flags: /O2 /GS- /TP
extern "C" {
int c1(char*); int c2(int); int sub_1407607c0(char* p){ int r=c1(p); if(!r) return r; return c2(*(int*)(p+180)); }
}
