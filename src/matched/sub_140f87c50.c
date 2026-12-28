// EH unwind funclet: conditional destructor, flag [rbp+0x30] bit 0x1, object via lea [rbp+0x60]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$0 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
int cond();
void z6(int,int,int,int,int,int);
struct L40{long long a[5]; L40(); L40(int); L40(const L40&); ~L40(); int x(); void v(); const char* p();}; void gL40(const L40&); void gvL40(L40); L40 mkL40();
struct L48{long long a[6]; L48(); L48(int); L48(const L48&); ~L48(); int x(); void v(); const char* p();}; void gL48(const L48&); void gvL48(L48); L48 mkL48();
L40 sub_140f87c50(bool c0,bool c1,bool c2,int a0,int a1,int a2,const L48& z){ int i0=cond(); sink(&i0); z6(1,1,1,1,1,1); gL40(c0 ? L40(1) : L40(2)); if (c1 && L40().x()) use(1); if (c2) use(L48().x()); else use(); L40 res; return res; }
