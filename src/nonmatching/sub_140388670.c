struct Dev { virtual void Dev_p0(); virtual void Dev_p1(); virtual void Dev_p2(); virtual void Dev_p3(); virtual void Dev_p4(); virtual void Dev_p5(); virtual void Dev_p6(); virtual void Dev_p7(); virtual void Dev_p8(); virtual void Dev_p9(); virtual void Dev_p10(); virtual void Dev_p11(); virtual void Dev_p12(); virtual void Dev_p13(); virtual void Dev_p14(); virtual void Dev_p15(); virtual void Dev_p16(); virtual void Dev_p17(); virtual void Dev_p18(); virtual void Dev_p19(); virtual void Dev_p20(); virtual void Dev_p21(); virtual void Dev_p22(); virtual void Dev_p23(); virtual void Dev_p24(); virtual void Dev_p25(); virtual void Dev_p26(); virtual void Dev_p27(); virtual void Dev_p28(); virtual void Dev_p29(); virtual void Dev_p30(); virtual void Dev_p31(); virtual void Dev_p32(); virtual void Dev_p33(); virtual void Dev_p34(); virtual void Dev_p35(); virtual void Dev_p36(); virtual void Dev_p37(); virtual void Dev_p38(); virtual void Dev_p39(); virtual void Dev_p40(); virtual void Dev_p41(); virtual void Dev_p42(); virtual void Dev_p43(); virtual void Dev_p44(); virtual void Dev_p45(); virtual void Dev_p46(); virtual void Dev_p47(); virtual void Dev_p48(); virtual void Dev_p49(); virtual void Dev_p50(); virtual void Dev_p51(); virtual void Dev_p52(); virtual void Dev_p53(); virtual void Dev_p54(); virtual long Clip(unsigned, const float*); virtual void Dev_p56(); virtual long SRS(unsigned, unsigned); };
void f(char* self, unsigned i, const float* plane)
{
    unsigned* m = (unsigned*)(self + 0x5e8);
    Dev** d = (Dev**)(self + 0x4c8);
    unsigned bit = 1 << i;
    if (plane) {
        (*d)->Clip(i, plane);
        bit |= *m;
    } else bit = ~bit & *m;
    *m = bit;
    (*d)->SRS(0x98, bit);
}
