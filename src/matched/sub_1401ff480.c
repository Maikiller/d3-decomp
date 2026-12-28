struct R { int a; int b; };
extern "C" void sub_1407f1520(R *, int, const char *);
extern "C" char g_141497260[];
extern "C" void sub_140207aa0(void *, int, const char *, const char *, void *);
struct Base { Base(); ~Base(); virtual void v(); };
struct A : Base { virtual void v(); A(); };
A::A()
{
    R r;
    sub_1407f1520(&r, 0x2e, "BattleNetAchievementsRewardTooltip");
    sub_140207aa0(this, r.b, "BattleNetAchievementsRewardTooltip_main.LayoutRoot.AchievementRewardTooltip", "reward tooltip", g_141497260);
}
