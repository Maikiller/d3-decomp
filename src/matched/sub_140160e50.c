// flags: /O2 /GS- /TP
extern "C" {
static int c1(unsigned);
int sub_140160e50(unsigned long long x){ int r=c1((unsigned)(x>>32)); if(r) return r+32; return c1((unsigned)x); }
#pragma code_seg(".text$zz")
extern int tab[];
__declspec(noinline) static int c1(unsigned v){ return tab[v&3]; }
}
