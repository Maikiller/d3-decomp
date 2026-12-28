__declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long g1;
typedef struct O{char p[0x120];unsigned x;} O;
unsigned f(void){ return (**(O***)TlsGetValue(g1))->x; }
