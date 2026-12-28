struct Str { char d[0x20]; Str(); ~Str(); void Assign(const char*); const char *c_str(); };
struct I {
  virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
  virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4(); virtual void a5(); virtual void a6(); virtual void a7(); virtual void a8(); virtual void a9();
  virtual void b0(); virtual void b1(); virtual void b2(); virtual void b3(); virtual void b4(); virtual void b5(); virtual void b6(); virtual void b7(); virtual void b8(); virtual void b9();
  virtual void c0(); virtual void c1(); virtual void c2(); virtual void c3(); virtual void c4(); virtual void c5(); virtual void c6(); virtual void c7(); virtual void c8();
  void *slot;
};
typedef int (*FindFn)(I*, const char*, Str*);
struct M { int a, b; int id1, id2; char name[1]; };
struct W { char p[0x20]; I *i; };
void *sub_14073f020(int);
W *sub_14036fb10();
void sub_140423e90(void*, void*, const char*);
void sub_14053bce0(char *m)
{
    if (m) {
        void *a = sub_14073f020(*(int*)(m + 0xc));
        void *b = sub_14073f020(*(int*)(m + 8));
        Str s;
        I *i = sub_14036fb10()->i;
        FindFn f = (FindFn)(*(void***)i)[39];
        if (!f(i, m + 0x10, &s))
            s.Assign(m + 0x10);
        sub_140423e90(a, b, s.c_str());
    }
}
