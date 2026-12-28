// flags: /O2 /TP /GS- /EHa
extern "C" void* vt[]; struct B{ B(); ~B(); }; struct sub_1405d93f0{ B b; sub_1405d93f0(); }; sub_1405d93f0::sub_1405d93f0(){ *(void**)this = vt; }
