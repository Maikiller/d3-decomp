__declspec(dllimport) void* __stdcall VirtualAlloc(void*, unsigned __int64, unsigned long, unsigned long);
void* sub_14016eab0(unsigned __int64 n){ if(!n) return 0; return VirtualAlloc(0, n, 0x1000, 4); }
