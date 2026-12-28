struct M { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual char v4(); };
extern "C" char* g_1417eec60;
bool sub_1408b58c0(char* p){
  if (*(volatile unsigned*)(p+0x10) & 1) { M* m = *(M**)(p+0x18); if (!m) m = *(M**)(g_1417eec60+0x18); return m->v4() != 0; }
  return false;
}
