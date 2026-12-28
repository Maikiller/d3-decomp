// flags: /O2 /TP /GS- /EHa
extern "C" void* vt[]; struct B{ B(); ~B(); }; struct sub_140df9160{ B b; sub_140df9160(); }; sub_140df9160::sub_140df9160(){ *(void**)this = vt; }
