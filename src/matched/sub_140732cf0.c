struct S { void *p[3]; ~S(); const char *c_str(); };
struct R { void *p; void init(const char *s, int n); __forceinline R(const char *s, int n) { init(s, n); } ~R(); };
struct Obj { virtual void v0(); virtual void v1(); virtual void v2(); virtual S name(); R make(const int &n); };

R Obj::make(const int &n)
{
    int v = n;
    return R(name().c_str(), v);
}
