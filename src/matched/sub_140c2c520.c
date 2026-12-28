// flags: /O2 /TP /GS-
extern "C" void g(void**);
struct S{ unsigned magic; }; extern "C" void sub_140c2c520(S* s){ if(s && s->magic==0xc0dedbad) g((void**)&s); }
