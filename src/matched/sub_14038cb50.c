struct Ctx { virtual void Ctx_p0(); virtual void Ctx_p1(); virtual void Ctx_p2(); virtual void Ctx_p3(); virtual void Ctx_p4(); virtual void Ctx_p5(); virtual void Ctx_p6(); virtual void Ctx_p7(); virtual void Ctx_p8(); virtual void Ctx_p9(); virtual void Ctx_p10(); virtual void Ctx_p11(); virtual void Ctx_p12(); virtual void Ctx_p13(); virtual void Ctx_p14(); virtual void Ctx_p15(); virtual void Ctx_p16(); virtual void Ctx_p17(); virtual void Ctx_p18(); virtual void Ctx_p19(); virtual void Ctx_p20(); virtual void Ctx_p21(); virtual void Ctx_p22(); virtual void Ctx_p23(); virtual void Ctx_p24(); virtual void Ctx_p25(); virtual void Ctx_p26(); virtual void SetA(void*); virtual void SetB(void*); virtual void Ctx_p29(); virtual void Ctx_p30(); virtual void Ctx_p31(); virtual void Ctx_p32(); virtual void Ctx_p33(); virtual void Ctx_p34(); virtual void Ctx_p35(); virtual void Ctx_p36(); virtual void Ctx_p37(); virtual void Ctx_p38(); virtual void Ctx_p39(); virtual void Ctx_p40(); virtual void Ctx_p41(); virtual void Ctx_p42(); virtual void Ctx_p43(); virtual void Ctx_p44(); virtual void Ctx_p45(); virtual void Ctx_p46(); virtual void Ctx_p47(); virtual void Ctx_p48(); virtual void Ctx_p49(); virtual void Ctx_p50(); virtual void Ctx_p51(); virtual void Ctx_p52(); virtual void Ctx_p53(); virtual void Ctx_p54(); virtual void Ctx_p55(); virtual void Ctx_p56(); virtual void Ctx_p57(); virtual void Ctx_p58(); virtual void Ctx_p59(); virtual void Ctx_p60(); virtual void Ctx_p61(); virtual void Ctx_p62(); virtual void Ctx_p63(); virtual void Ctx_p64(); virtual void Ctx_p65(); virtual void Ctx_p66(); virtual void Ctx_p67(); virtual void Ctx_p68(); virtual void Ctx_p69(); virtual void Ctx_p70(); virtual void Ctx_p71(); virtual void Ctx_p72(); virtual void Ctx_p73(); virtual void Ctx_p74(); virtual void Ctx_p75(); virtual void Ctx_p76(); virtual void Ctx_p77(); virtual void Ctx_p78(); virtual void Ctx_p79(); virtual void Ctx_p80(); virtual void Ctx_p81(); virtual void Ctx_p82(); virtual void Ctx_p83(); virtual void Ctx_p84(); virtual void Ctx_p85(); virtual void Ctx_p86(); virtual void Ctx_p87(); virtual void Ctx_p88(); virtual void Ctx_p89(); virtual void Ctx_p90(); virtual void Ctx_p91(); virtual void Ctx_p92(); virtual void Ctx_p93(); virtual void Ctx_p94(); virtual void Ctx_p95(); virtual void Ctx_p96(); virtual void Ctx_p97(); virtual void Ctx_p98(); virtual void Ctx_p99(); virtual void Ctx_p100(); virtual void Ctx_p101(); virtual void Ctx_p102(); virtual void Ctx_p103(); virtual void Ctx_p104(); virtual void Ctx_p105(); virtual void Ctx_p106(); virtual void Ctx_p107(); virtual void Ctx_p108(); virtual void Ctx_p109(); virtual void Clear(); };
void enter(void*);
void leave(void*);
struct __declspec(code_seg(".text$zz")) Guard { void* p; __forceinline Guard(void* c) : p(c) { enter(p); } __forceinline ~Guard() { leave(p); } };
struct G { char pad[0x18c]; int flag; };
struct R { char pad[0x20]; G* g; };
R* root();
int f(char* self)
{
    Guard g(self + 0x2a0);
    *(int*)(self + 0x270) = -1;
    (*(Ctx**)(self + 0xa0))->Clear();
    (*(Ctx**)(self + 0x908))->Clear();
    if (root()->g->flag == 0) {
        int n = *(int*)(self + 0xe8);
        if (n - *(int*)(self + 0xe4) < 5) {
            __int64 i = (__int64)(n % 5) + 5;
            (*(Ctx**)(self + 0xa0))->SetA(*(void**)(self + i * 48));
            (*(Ctx**)(self + 0xa0))->SetB(*(void**)(self + i * 48 + 8));
        }
    }
    return 1;
}
