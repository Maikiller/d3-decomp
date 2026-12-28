// flags: /O2 /TP /GS-
struct S{ void* a; void* b; void* (*f)(); }; extern "C" S* gs;
extern "C" void* sub_140ead1e0(){ S* s=gs; void*(*f)()=(void*(*)())((void**)s)[2]; void* r; if(f && (r=f())) return r; return *(void**)s; }
