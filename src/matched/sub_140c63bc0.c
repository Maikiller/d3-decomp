// flags: /O2 /TP /GS-
extern "C" __declspec(dllimport) void d(void*); extern "C" void g(void*);
extern "C" void sub_140c63bc0(char* p){ if(p){ g(p+8); d(p); } }
