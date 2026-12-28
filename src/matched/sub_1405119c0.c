// flags: /O2 /TP /GS- /EHa
extern "C" void* vt[]; struct B{ B(); ~B(); }; struct sub_1405119c0{ B b; sub_1405119c0(); }; sub_1405119c0::sub_1405119c0(){ *(void**)this = vt; }
