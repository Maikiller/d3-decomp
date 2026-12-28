extern unsigned long tls;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
struct T { int g(int, void**); };
T* find(void*, int);
int f(char* s){
  int id = *(int*)(s+8);
  if (id != -1) {
    void* m = *(void**)(*(char**)*(void**)TlsGetValue(tls) + 0x198);
    if (m) {
      T* r = find(*(void**)m, id);
      if (r) {
        void* out = 0;
        return r->g(*(int*)(s+0xc), &out);
      }
    }
  }
  return -1;
}
