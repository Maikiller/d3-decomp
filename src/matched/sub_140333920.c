// flags: /O2 /TP /GS-
extern "C" int g(void*); extern "C" void h(void*);
extern "C" void sub_140333920(void* p){ if(!g(p)) h(p); }
