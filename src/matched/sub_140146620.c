// flags: /O2 /TP /GS- /EHa
extern "C" void* vt[]; struct B{ B(); ~B(); }; struct sub_140146620{ B b; sub_140146620(); }; sub_140146620::sub_140146620(){ *(void**)this = vt; }
