// EH unwind funclet: conditional destructor, flag [rbp+0x20] bit 0x1, object via lea [rbp+0x28]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$0 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
int cond();
struct C72{char a[72]; C72(); C72(int); C72(const C72&); ~C72(); int x(); void v(); const char* p();}; void gC72(const C72&); void gvC72(C72); C72 mkC72();
struct L48{long long a[6]; L48(); L48(int); L48(const L48&); ~L48(); int x(); void v(); const char* p();}; void gL48(const L48&); void gvL48(L48); L48 mkL48();
int sub_140f94d10(bool c0,int a0,int a1,int a2,const C72& z){ int i0=cond(); sink(&i0); c0 ? L48().v() : (void)0; use(i0); return cond(); }
