// flags: /O2 /TP /GS- /EHa
extern "C" void* vt[]; struct B{ B(); ~B(); }; struct sub_140e236c0{ B b; sub_140e236c0(); }; sub_140e236c0::sub_140e236c0(){ *(void**)this = vt; }
