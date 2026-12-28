struct Dev { virtual void Dev_p0(); virtual void Dev_p1(); virtual void Dev_p2(); virtual void Dev_p3(); virtual void Dev_p4(); virtual void Dev_p5(); virtual void Dev_p6(); virtual void Dev_p7(); virtual void Dev_p8(); virtual void Dev_p9(); virtual void Dev_p10(); virtual void Dev_p11(); virtual void Dev_p12(); virtual void Dev_p13(); virtual void Dev_p14(); virtual void Dev_p15(); virtual void Dev_p16(); virtual void Dev_p17(); virtual void Dev_p18(); virtual void Dev_p19(); virtual void Dev_p20(); virtual void Dev_p21(); virtual void Dev_p22(); virtual void Dev_p23(); virtual void Dev_p24(); virtual void Dev_p25(); virtual void Dev_p26(); virtual void Dev_p27(); virtual void Dev_p28(); virtual void Dev_p29(); virtual void Dev_p30(); virtual void Dev_p31(); virtual void Dev_p32(); virtual void Dev_p33(); virtual void Dev_p34(); virtual void Dev_p35(); virtual void Dev_p36(); virtual void Dev_p37(); virtual void Dev_p38(); virtual void Dev_p39(); virtual void Dev_p40(); virtual void Dev_p41(); virtual void Dev_p42(); virtual void Dev_p43(); virtual void Dev_p44(); virtual void Dev_p45(); virtual void Dev_p46(); virtual void Dev_p47(); virtual void Dev_p48(); virtual void Dev_p49(); virtual void Dev_p50(); virtual void Dev_p51(); virtual void Dev_p52(); virtual void Dev_p53(); virtual void Dev_p54(); virtual void Dev_p55(); virtual void Dev_p56(); virtual long SRS(unsigned, unsigned); };
static unsigned cvA(unsigned);
static unsigned cvB(unsigned);
void f(char* self, unsigned en, unsigned src, unsigned dst, unsigned op)
{
    (*(Dev**)(self + 0x4c8))->SRS(0x1b, en);
    if (en) {
        (*(Dev**)(self + 0x4c8))->SRS(0x13, cvA(src));
        (*(Dev**)(self + 0x4c8))->SRS(0x14, cvA(dst));
        (*(Dev**)(self + 0x4c8))->SRS(0xab, cvB(op));
        (*(Dev**)(self + 0x4c8))->SRS(0xc1, 0xffffff);
    }
}
#pragma code_seg(".text$zz")
__declspec(noinline) static unsigned cvA(unsigned x)
{
    switch (x) {
    case 1: return 1;
    case 2: return 2;
    case 3: return 3;
    case 4: return 4;
    case 5: return 5;
    case 6: return 6;
    case 7: return 9;
    case 8: return 10;
    case 9: return 7;
    case 10: return 8;
    case 11: return 14;
    default: return 1;
    }
}
__declspec(noinline) static unsigned cvB(unsigned x)
{
    switch (x) {
    case 1: return 1;
    case 2: return 2;
    case 3: return 3;
    case 4: return 4;
    case 5: return 5;
    default: return 1;
    }
}
