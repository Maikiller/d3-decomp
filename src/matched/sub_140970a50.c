extern "C" void sub_140175be0(void *);
extern "C" void sub_140175470(void *, unsigned __int64);
struct Str { void *p; __int64 size, cap; char sso[0x10]; ~Str() { if (cap >= 0) sub_140175be0(p); } void operator delete(void *q) { sub_140175470(q, 0x28); } };
struct M { char pad[0x18]; Str *s; int kind; 
  void clear() { switch (kind) { case 4: delete s; break; case 5: delete s; break; } kind = 0; } };
extern "C" void sub_140970a50(M *m) { m->clear(); }
