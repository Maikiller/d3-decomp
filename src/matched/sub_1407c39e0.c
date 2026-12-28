extern "C" void sub_140175be0(void*); extern "C" void sub_140175470(void*, int);
extern "C" void* g_14180aec8; extern "C" char* g_14178f830;
struct D { virtual void v0(int); };
void sub_1407c39e0(char* t){
  char* s = *(char**)(t+0x28);
  if (s != g_14180aec8 && s) { if (*(__int64*)(s+0x10) >= 0) sub_140175be0(*(void**)s); sub_140175470(s, 0x28); }
  if (t != g_14178f830) {
    D* a = *(D**)(t+0x18); if (a) a->v0(1);
    D* b = *(D**)(t+0x20); if (b) b->v0(1);
  }
}
