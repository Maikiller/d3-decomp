struct SCh { virtual void SCh_p0(); virtual void SCh_p1(); virtual void SCh_p2(); virtual void SCh_p3(); virtual void SCh_p4(); virtual void SCh_p5(); virtual void SCh_p6(); virtual void SCh_p7(); virtual long Present(unsigned, unsigned); };
struct Dv { virtual void Dv_p0(); virtual void Dv_p1(); virtual void Dv_p2(); virtual void Dv_p3(); virtual void Dv_p4(); virtual void Dv_p5(); virtual void Dv_p6(); virtual void Dv_p7(); virtual void Dv_p8(); virtual void Dv_p9(); virtual void Dv_p10(); virtual void Dv_p11(); virtual void Dv_p12(); virtual void Dv_p13(); virtual void Dv_p14(); virtual void Dv_p15(); virtual void Dv_p16(); virtual void Dv_p17(); virtual void Dv_p18(); virtual void Dv_p19(); virtual void Dv_p20(); virtual void Dv_p21(); virtual void Dv_p22(); virtual void Dv_p23(); virtual void Dv_p24(); virtual void Dv_p25(); virtual void Dv_p26(); virtual void Dv_p27(); virtual void Dv_p28(); virtual void Dv_p29(); virtual void Dv_p30(); virtual void Dv_p31(); virtual void Dv_p32(); virtual void Dv_p33(); virtual void Dv_p34(); virtual void Dv_p35(); virtual void Dv_p36(); virtual void Dv_p37(); virtual void Dv_p38(); virtual long Reason(); };
int log_on(int, int, int);
void log_msg(int, int, int, const char*, ...);
const char* err_str(long);
extern const char kFmt[];
void lost(int);
int* vsync();
void post(void*);
int f(char* self)
{
    unsigned s = *(unsigned*)vsync();
    if ((*(SCh**)(self + 0x90))->Present(s != 0, 0) == (long)0x887a0005) {
        long r = (*(Dv**)(self + 0x98))->Reason();
        if (log_on(2, 3, 0)) log_msg(2, 3, 0, kFmt, r, err_str(r));
        *(unsigned*)(self + 0x4c) |= 0x40;
        lost(1);
    }
    post(self);
    return 1;
}
