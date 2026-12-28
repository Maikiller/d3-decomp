// flags: /O2 /GS- /TP
extern "C" {
unsigned c1(void*); extern int g; unsigned sub_1407ee1b0(unsigned* p){ unsigned n=c1(&g); return *p%n; }
}
