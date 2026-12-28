// flags: /O2 /TP /GS-
extern "C" unsigned g(void*,int); extern "C" unsigned h();
extern "C" int sub_14073ead0(void* p){ unsigned a=g(p,-3246); return h()>=a; }
