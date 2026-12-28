// flags: /O2 /TP /GS- /EHa
extern "C" void* vt[]; struct B{ B(); ~B(); }; struct sub_140510aa0{ B b; sub_140510aa0(); }; sub_140510aa0::sub_140510aa0(){ *(void**)this = vt; }
