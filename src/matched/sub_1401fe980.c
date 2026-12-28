struct R { int a; int b; };
extern "C" void sub_1407f1520(R *, int, const char *);
extern "C" char g_14149726c[];
extern "C" void sub_140207aa0(void *, int, const char *, const char *, void *);
struct Base { Base(); ~Base(); virtual void v(); };
struct A : Base { virtual void v(); A(); };
A::A()
{
    R r;
    sub_1407f1520(&r, 0x2e, "BattleNetArmorSetRewardTooltip");
    sub_140207aa0(this, r.b, "BattleNetArmorSetRewardTooltip_main.LayoutRoot.TooltipWrapper", "ArmorSetReward tooltip", g_14149726c);
}
