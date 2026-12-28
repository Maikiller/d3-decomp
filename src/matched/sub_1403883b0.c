struct Dev { virtual void Dev_p0(); virtual void Dev_p1(); virtual void Dev_p2(); virtual void Dev_p3(); virtual void Dev_p4(); virtual void Dev_p5(); virtual void Dev_p6(); virtual void Dev_p7(); virtual void Dev_p8(); virtual void Dev_p9(); virtual void Dev_p10(); virtual void Dev_p11(); virtual void Dev_p12(); virtual void Dev_p13(); virtual void Dev_p14(); virtual void Dev_p15(); virtual void Dev_p16(); virtual void Dev_p17(); virtual void Dev_p18(); virtual void Dev_p19(); virtual void Dev_p20(); virtual void Gamma(unsigned, unsigned, const void*); };
extern "C" __declspec(dllimport) void* __stdcall GetDC(void*);
extern "C" __declspec(dllimport) int __stdcall ReleaseDC(void*, void*);
extern "C" __declspec(dllimport) int __stdcall SetDeviceGammaRamp(void*, void*);
void f(char* self, int win)
{
    void* ramp = self + 0xc00;
    if (*(int*)(self + 0x580)) {
        if (win) {
            void* dc = GetDC(0);
            if (dc) {
                SetDeviceGammaRamp(dc, ramp);
                ReleaseDC(0, dc);
            }
        }
    } else {
        Dev* d = *(Dev**)(self + 0x4c8);
        if (d) d->Gamma(0, (*(unsigned*)(self + 0x5c) >> 1) & 1, ramp);
    }
}
