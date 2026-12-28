// flags: /O2 /TP /GS- /EHa
extern "C" void* vt[]; struct B{ B(); ~B(); }; struct sub_140dfc330{ B b; sub_140dfc330(); }; sub_140dfc330::sub_140dfc330(){ *(void**)this = vt; }
