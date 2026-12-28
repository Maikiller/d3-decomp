struct R { int a; int b; };
extern "C" void sub_1407f1520(R *, int, const char *);
extern "C" char g_141497264[];
extern "C" void sub_140207aa0(void *, int, const char *, const char *, void *);
struct Base { Base(); ~Base(); virtual void v(); };
struct A : Base { virtual void v(); A(); };
A::A()
{
    R r;
    sub_1407f1520(&r, 0x2e, "BattleNetInGamePortraitTooltip");
    sub_140207aa0(this, r.b, "BattleNetInGamePortraitTooltip_main.LayoutRoot.PortraitTooltip", "in game portrait tooltip", g_141497264);
}
