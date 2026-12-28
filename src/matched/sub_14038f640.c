struct Ctx { virtual void Ctx_p0(); virtual void Ctx_p1(); virtual void Ctx_p2(); virtual void Ctx_p3(); virtual void Ctx_p4(); virtual void Ctx_p5(); virtual void Ctx_p6(); virtual void Ctx_p7(); virtual void Ctx_p8(); virtual void Ctx_p9(); virtual void Ctx_p10(); virtual void Ctx_p11(); virtual void Ctx_p12(); virtual void Ctx_p13(); virtual void Ctx_p14(); virtual void Ctx_p15(); virtual void Ctx_p16(); virtual void Ctx_p17(); virtual void Ctx_p18(); virtual void Ctx_p19(); virtual void Ctx_p20(); virtual void Ctx_p21(); virtual void Ctx_p22(); virtual void Ctx_p23(); virtual void Ctx_p24(); virtual void Ctx_p25(); virtual void Ctx_p26(); virtual void Ctx_p27(); virtual void Ctx_p28(); virtual void Ctx_p29(); virtual void Ctx_p30(); virtual void Ctx_p31(); virtual void Ctx_p32(); virtual void OM(unsigned, void**, void*); };
struct Self { virtual void Self_p0(); virtual void Self_p1(); virtual void Self_p2(); virtual void Self_p3(); virtual void Self_p4(); virtual void Self_p5(); virtual void Self_p6(); virtual void Self_p7(); virtual void Self_p8(); virtual void Self_p9(); virtual void Self_p10(); virtual void Self_p11(); virtual void Self_p12(); virtual void Self_p13(); virtual void Self_p14(); virtual void Self_p15(); virtual void Self_p16(); virtual void Self_p17(); virtual void Self_p18(); virtual void Self_p19(); virtual void Self_p20(); virtual void Self_p21(); virtual void Self_p22(); virtual void Self_p23(); virtual void Self_p24(); virtual void Self_p25(); virtual void Self_p26(); virtual void Self_p27(); virtual void Self_p28(); virtual void Self_p29(); virtual void Self_p30(); virtual void Self_p31(); virtual void Self_p32(); virtual void Self_p33(); virtual void Self_p34(); virtual void Self_p35(); virtual void Self_p36(); virtual void Self_p37(); virtual void Self_p38(); virtual void Self_p39(); virtual void Self_p40(); virtual void Self_p41(); virtual void Self_p42(); virtual void Self_p43(); virtual void Self_p44(); virtual void Self_p45(); virtual void Self_p46(); virtual void Self_p47(); virtual void Self_p48(); virtual void Self_p49(); virtual void Self_p50(); virtual void Self_p51(); virtual void Self_p52(); virtual void Self_p53(); virtual void Self_p54(); virtual void Self_p55(); virtual void Self_p56(); virtual void Self_p57(); virtual void Self_p58(); virtual void Self_p59(); virtual void Self_p60(); virtual void Self_p61(); virtual void Self_p62(); virtual void Self_p63(); virtual void Self_p64(); virtual void Self_p65(); virtual void Self_p66(); virtual void Self_p67(); virtual void Self_p68(); virtual void Self_p69(); virtual void Self_p70(); virtual void Self_p71(); virtual void Self_p72(); virtual void Self_p73(); virtual void Self_p74(); virtual void Self_p75(); virtual void Self_p76(); virtual void Self_p77(); virtual void Self_p78(); virtual void Self_p79(); virtual void Self_p80(); virtual void Self_p81(); virtual void Self_p82(); virtual void Self_p83(); virtual void Self_p84(); virtual void Self_p85(); virtual void Self_p86(); virtual void Self_p87(); virtual void Self_p88(); virtual void Self_p89(); virtual void Self_p90(); virtual void Self_p91(); virtual void Self_p92(); virtual void Self_p93(); virtual void Self_p94(); virtual void Self_p95(); virtual void Self_p96(); virtual void Self_p97(); virtual void Self_p98(); virtual void Self_p99(); virtual void Self_p100(); virtual void Self_p101(); virtual int Idx(); };
struct C { char pad[0x38]; void* rtv; };
struct D { char pad[0x40]; void* dsv; };
struct E { char pad[0x908]; Ctx* ctx; char p2[8]; C* c0; C* c1; D* cd; C* n0; C* n1; D* nd; };
void f(Self* s)
{
    E* e = (E*)((char*)s + (__int64)s->Idx() * 0x30a0);
    int a = 0, b = 0;
    C* c0 = e->c0;
    if (c0 != e->n0) { e->c0 = e->n0; a = 1; c0 = e->n0; }
    C* c1 = e->c1;
    if (c1 != e->n1) { e->c1 = e->n1; a = 1; c1 = e->n1; }
    D* cd = e->cd;
    if (cd != e->nd) { e->cd = e->nd; b = 1; cd = e->nd; }
    if (a || b) {
        void* v[2];
        v[0] = c0 ? c0->rtv : 0;
        v[1] = c1 ? c1->rtv : 0;
        e->ctx->OM(2, v, cd ? cd->dsv : 0);
    }
}
