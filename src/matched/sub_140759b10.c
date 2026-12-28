// flags: /O2 /TP /GS-
extern "C" int g(void*,int); extern "C" int h();
extern "C" int sub_140759b10(void* p){ int a=g(p,-3716); return a/h(); }
