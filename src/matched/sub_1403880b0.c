struct Dev { virtual void Dev_p0(); virtual void Dev_p1(); virtual void Dev_p2(); virtual void Dev_p3(); virtual void Dev_p4(); virtual void Dev_p5(); virtual void Dev_p6(); virtual void Dev_p7(); virtual void Dev_p8(); virtual void Dev_p9(); virtual void Dev_p10(); virtual void Dev_p11(); virtual void Dev_p12(); virtual void Dev_p13(); virtual void Dev_p14(); virtual void Dev_p15(); virtual void Dev_p16(); virtual void Dev_p17(); virtual void Dev_p18(); virtual void Dev_p19(); virtual void Dev_p20(); virtual void Dev_p21(); virtual void Dev_p22(); virtual void Dev_p23(); virtual void Dev_p24(); virtual void Dev_p25(); virtual void Dev_p26(); virtual void Dev_p27(); virtual void Dev_p28(); virtual void Dev_p29(); virtual void Dev_p30(); virtual void Dev_p31(); virtual void Dev_p32(); virtual void Dev_p33(); virtual void Dev_p34(); virtual void Dev_p35(); virtual void Dev_p36(); virtual void Dev_p37(); virtual void Dev_p38(); virtual void Dev_p39(); virtual void Dev_p40(); virtual void Dev_p41(); virtual void Dev_p42(); virtual void Dev_p43(); virtual void Dev_p44(); virtual void Dev_p45(); virtual void Dev_p46(); virtual void Dev_p47(); virtual void Dev_p48(); virtual void Dev_p49(); virtual void Dev_p50(); virtual void Dev_p51(); virtual void Dev_p52(); virtual void Dev_p53(); virtual void Dev_p54(); virtual void Dev_p55(); virtual void Dev_p56(); virtual void Dev_p57(); virtual void Dev_p58(); virtual void Dev_p59(); virtual void Dev_p60(); virtual void Dev_p61(); virtual void Dev_p62(); virtual void Dev_p63(); virtual void Dev_p64(); virtual void Dev_p65(); virtual void Dev_p66(); virtual void Dev_p67(); virtual void Dev_p68(); virtual void Dev_p69(); virtual void Dev_p70(); virtual void Dev_p71(); virtual void Dev_p72(); virtual void Dev_p73(); virtual void Dev_p74(); virtual void Dev_p75(); virtual void Dev_p76(); virtual void Dev_p77(); virtual void Dev_p78(); virtual void Dev_p79(); virtual void Dev_p80(); virtual void Dev_p81(); virtual void Dev_p82(); virtual void Dev_p83(); virtual void Dev_p84(); virtual void Dev_p85(); virtual void Dev_p86(); virtual void Dev_p87(); virtual void Dev_p88(); virtual void Dev_p89(); virtual void Dev_p90(); virtual void Dev_p91(); virtual void Dev_p92(); virtual void Dev_p93(); virtual void Dev_p94(); virtual void Dev_p95(); virtual void Dev_p96(); virtual void Dev_p97(); virtual void Dev_p98(); virtual void Dev_p99(); virtual long Set(unsigned, void*, unsigned, unsigned); };
struct Res { char pad[0x10]; void* vb; };
struct Ty { unsigned v; char pad[12]; };
extern Ty tbl[];
void f(char* self, unsigned i, Res* r, unsigned off, int type)
{
    if (((Res**)(self + 0x5a8))[i] == r && ((unsigned*)(self + 0x5c0))[i] == off) return;
    unsigned stride = type != -1 ? tbl[type].v : 0;
    ((int*)(self + 0x1208))[i] = type;
    ((Res**)(self + 0x5a8))[i] = r;
    ((unsigned*)(self + 0x5c0))[i] = off;
    ((unsigned*)(self + 0x5cc))[i] = stride;
    Dev* d = *(Dev**)(self + 0x4c8);
    if (!r) d->Set(i, 0, 0, 0);
    else d->Set(i, r->vb, off, stride);
}
