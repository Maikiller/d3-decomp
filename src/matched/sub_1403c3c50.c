// flags: /O2 /TP /GS- /EHa
extern "C" void* vt[]; struct B{ B(); ~B(); }; struct sub_1403c3c50{ B b; sub_1403c3c50(); }; sub_1403c3c50::sub_1403c3c50(){ *(void**)this = vt; }
