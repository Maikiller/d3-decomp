// sub_1406ee400 (30 bytes) flags: /O2 /GS- /TP
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
struct V { char p[0x48]; int x; };
extern unsigned long gi;
int f(){ return (**(V***)TlsGetValue(gi))->x; }
