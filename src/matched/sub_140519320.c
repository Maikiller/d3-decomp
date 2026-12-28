// flags: /O2 /TP /GS- /EHa
extern "C" void* vt[]; struct B{ B(); ~B(); }; struct sub_140519320{ B b; sub_140519320(); }; sub_140519320::sub_140519320(){ *(void**)this = vt; }
