struct Ctx { virtual void Ctx_p0(); virtual void Ctx_p1(); virtual void Ctx_p2(); virtual void Ctx_p3(); virtual void Ctx_p4(); virtual void Ctx_p5(); virtual void Ctx_p6(); virtual void Ctx_p7(); virtual void Ctx_p8(); virtual void Ctx_p9(); virtual void Ctx_p10(); virtual void Ctx_p11(); virtual void Ctx_p12(); virtual void Ctx_p13(); virtual void Ctx_p14(); virtual void Unmap(void*, unsigned); virtual void Ctx_p16(); virtual void Ctx_p17(); virtual void Ctx_p18(); virtual void Ctx_p19(); virtual void Ctx_p20(); virtual void Ctx_p21(); virtual void Ctx_p22(); virtual void Ctx_p23(); virtual void Ctx_p24(); virtual void Ctx_p25(); virtual void Ctx_p26(); virtual void Ctx_p27(); virtual void Ctx_p28(); virtual void Ctx_p29(); virtual void Ctx_p30(); virtual void Ctx_p31(); virtual void Ctx_p32(); virtual void Ctx_p33(); virtual void Ctx_p34(); virtual void Ctx_p35(); virtual void Ctx_p36(); virtual void Ctx_p37(); virtual void Ctx_p38(); virtual void Ctx_p39(); virtual void Ctx_p40(); virtual void Ctx_p41(); virtual void Ctx_p42(); virtual void Ctx_p43(); virtual void Ctx_p44(); virtual void Ctx_p45(); virtual void Copy(void*, unsigned, unsigned, unsigned, unsigned, void*, unsigned, const void*); };
struct Self { virtual void Self_p0(); virtual void Self_p1(); virtual void Self_p2(); virtual void Self_p3(); virtual void Self_p4(); virtual void Self_p5(); virtual void Self_p6(); virtual void Self_p7(); virtual void Self_p8(); virtual void Self_p9(); virtual void Self_p10(); virtual void Self_p11(); virtual void Self_p12(); virtual void Self_p13(); virtual void Self_p14(); virtual void Self_p15(); virtual void Self_p16(); virtual void Self_p17(); virtual void Self_p18(); virtual void Self_p19(); virtual void Self_p20(); virtual void Self_p21(); virtual void Self_p22(); virtual void Self_p23(); virtual void Self_p24(); virtual void Self_p25(); virtual void Self_p26(); virtual void Self_p27(); virtual void Self_p28(); virtual void Self_p29(); virtual void Self_p30(); virtual void Self_p31(); virtual void Self_p32(); virtual void Self_p33(); virtual void Self_p34(); virtual void Self_p35(); virtual void Self_p36(); virtual void Self_p37(); virtual void Self_p38(); virtual void Self_p39(); virtual void Self_p40(); virtual void Self_p41(); virtual void Self_p42(); virtual void Self_p43(); virtual void Self_p44(); virtual void Self_p45(); virtual void Self_p46(); virtual void Self_p47(); virtual void Self_p48(); virtual void Self_p49(); virtual void Self_p50(); virtual void Self_p51(); virtual void Self_p52(); virtual void Self_p53(); virtual void Self_p54(); virtual void Self_p55(); virtual void Self_p56(); virtual void Self_p57(); virtual void Self_p58(); virtual void Self_p59(); virtual void Self_p60(); virtual void Self_p61(); virtual void Self_p62(); virtual void Self_p63(); virtual void Self_p64(); virtual void Self_p65(); virtual void Self_p66(); virtual void Self_p67(); virtual void Self_p68(); virtual void Self_p69(); virtual void Self_p70(); virtual void Self_p71(); virtual void Self_p72(); virtual void Self_p73(); virtual void Self_p74(); virtual void Self_p75(); virtual void Self_p76(); virtual void Self_p77(); virtual void Self_p78(); virtual void Self_p79(); virtual void Self_p80(); virtual void Self_p81(); virtual void Self_p82(); virtual void Self_p83(); virtual void Self_p84(); virtual void Self_p85(); virtual void Self_p86(); virtual void Self_p87(); virtual void Self_p88(); virtual void Self_p89(); virtual void Self_p90(); virtual void Self_p91(); virtual void Self_p92(); virtual void Self_p93(); virtual void Self_p94(); virtual void Self_p95(); virtual void Self_p96(); virtual void Self_p97(); virtual void Self_p98(); virtual void Self_p99(); virtual void Self_p100(); virtual void Self_p101(); virtual int Idx(); };
void enter(void*);
void leave(void*);
struct __declspec(code_seg(".text$zz")) Guard { void* p; __forceinline Guard(void* c) : p(c) { enter(p); } __forceinline ~Guard() { leave(p); } };
struct T { int def; char pad[4]; int dirty; char pad2[16 - 12]; void* staging; void* res; };
void f(Self* s, T* t, unsigned sub)
{
    char* self = (char*)s;
    if (t->def) {
        (*(Ctx**)(self + (__int64)s->Idx() * 0x30a0 + 0x908))->Unmap(t->res, sub);
    } else {
        Guard g(self + 0x2a0);
        if (!t->staging) {
            (*(Ctx**)(self + 0xa0))->Unmap(t->res, sub);
        } else {
            (*(Ctx**)(self + 0xa0))->Unmap(t->staging, sub);
            if (t->dirty) {
                (*(Ctx**)(self + 0xa0))->Copy(t->res, sub, 0, 0, 0, t->staging, sub, 0);
                t->dirty = 0;
            }
        }
    }
}
