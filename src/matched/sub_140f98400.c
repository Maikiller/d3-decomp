// EH unwind funclet: conditional destructor, flag [rbp+0x30] bit 0x40, object via lea [rbp+0x40]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$6 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
int cond();
void usep(const void*);
void z5(int,int,int,int,int);
struct L40{long long a[5]; L40(); L40(int); L40(const L40&); ~L40(); int x(); void v(); const char* p();}; void gL40(const L40&); void gvL40(L40); L40 mkL40();
struct L48{long long a[6]; L48(); L48(int); L48(const L48&); ~L48(); int x(); void v(); const char* p();}; void gL48(const L48&); void gvL48(L48); L48 mkL48();
struct I48{int a[12]; I48(); I48(int); I48(const I48&); ~I48(); int x(); void v(); const char* p();}; void gI48(const I48&); void gvI48(I48); I48 mkI48();
L40 sub_140f98400(int a0,int a1,const I48& z){ int i0=cond(); sink(&i0); z5(1,1,1,1,1); gL48(cond() ? L48(1) : L48(2)); use(cond() ? I48().x() : 0); usep(cond() ? &(const I48&)I48() : 0); gI48(cond() ? I48(1) : I48(2)); cond() && I48().x(); { int q = cond() ? L48().x() : 0; sink(&q); } L40 res; if (cond()) use(I48().x()); else use(); use(i0); return res; }
