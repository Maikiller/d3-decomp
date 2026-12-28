// flags: /O2 /TP /GS- /EHa
extern "C" void* vt[]; struct B{ B(); ~B(); }; struct sub_140519350{ B b; sub_140519350(); }; sub_140519350::sub_140519350(){ *(void**)this = vt; }
