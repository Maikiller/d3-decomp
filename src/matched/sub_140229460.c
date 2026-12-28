// flags: /O2 /TP /GS- /EHa
extern "C" void* vt[]; struct B{ B(); ~B(); }; struct sub_140229460{ B b; sub_140229460(); }; sub_140229460::sub_140229460(){ *(void**)this = vt; }
