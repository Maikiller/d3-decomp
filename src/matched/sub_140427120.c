// flags: /O2 /TP /GS-
extern "C" void g(int); extern "C" void h(int,void*);
extern "C" void sub_140427120(void* p){ g(4); h(-1,p); }
