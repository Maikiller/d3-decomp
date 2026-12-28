__declspec(dllimport) void imp(void*);
void f(void**p){ imp(p); *p=0; }
