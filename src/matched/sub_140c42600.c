struct V { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual bool m(); };
extern "C" bool sub_140c42600(char* o) { V* p = *(V**)(o + 8); int x = p ? p->m() : 0; return x != 0; }
