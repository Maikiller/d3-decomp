// flags: /O2 /TP /GS-
extern "C" int g(void*,int); extern "C" int h();
extern "C" int sub_14075c0b0(void* p){ return g(p,0xfffff17d-0x100000000)/h(); }
