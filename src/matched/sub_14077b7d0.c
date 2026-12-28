// flags: /O2 /TP /GS-
struct X{ int a; int f; }; extern "C" int g(void*,int); extern "C" X* h(int);
extern "C" int sub_14077b7d0(void* p){ int r=g(p,-1); h(r)->f|=1; return r; }
