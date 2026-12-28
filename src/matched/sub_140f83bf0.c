// EH unwind funclet: conditional destructor, flag [rbp+0x30] bit 0x40, object via lea [rbp+0x38]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$6 (.text$x) of the synthetic parent below
int cond();
void usep(const void*);
void z6(int,int,int,int,int,int);
struct L16{long long a[2]; L16(); L16(int); L16(const L16&); ~L16(); int x(); void v(); const char* p();}; void gL16(const L16&); void gvL16(L16); L16 mkL16();
struct I16{int a[4]; I16(); I16(int); I16(const I16&); ~I16(); int x(); void v(); const char* p();}; void gI16(const I16&); void gvI16(I16); I16 mkI16();
I16 sub_140f83bf0(const L16& z){ I16 res; z6(1,1,1,1,1,1); usep(cond() ? L16().p() : ""); usep(cond() ? L16().p() : ""); usep(cond() ? L16().p() : ""); usep(cond() ? L16().p() : ""); usep(cond() ? L16().p() : ""); usep(cond() ? L16().p() : ""); usep(cond() ? L16().p() : ""); return res; }
