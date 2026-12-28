// flags: /O2 /GS- /TP
extern "C" {
__declspec(dllimport) int c1(void*,unsigned long long); bool sub_1401264e0(void* h,unsigned n){ if(!c1(h,n)) return n>=28; return false; }
}
