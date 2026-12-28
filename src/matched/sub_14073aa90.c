// flags: /O2 /GS- /TP
extern "C" {
int c1(unsigned char*); int sub_14073aa90(unsigned char* p){ int r=c1(p); if(!r) return r; return p[0x1d8]&1; }
}
