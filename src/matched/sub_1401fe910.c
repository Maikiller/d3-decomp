struct R { int a; int b; };
extern "C" void sub_1407f1520(R *, int, const char *);
extern "C" char g_14149725c[];
extern "C" void sub_140207aa0(void *, int, const char *, const char *, void *);
struct Base { Base(); ~Base(); virtual void v(); };
struct A : Base { virtual void v(); A(); };
A::A()
{
    R r;
    sub_1407f1520(&r, 0x2e, "BattleNetAchievementsTooltip");
    sub_140207aa0(this, r.b, "BattleNetAchievementsTooltip_main.LayoutRoot.AchievementsTooltip", "Achievement tooltip", g_14149725c);
}
