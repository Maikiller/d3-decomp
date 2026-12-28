struct I { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual long M(unsigned, unsigned, unsigned, unsigned, unsigned); };
int log_on(int, int, int);
void log_msg(int, int, int, const char*, ...);
extern const char kFmt[];
int f(char* self, char* desc)
{
    *(unsigned*)(desc + 8) = 0x15;
    int hr;
    if ((hr = (*(I**)(self + 0x4c0))->M(*(unsigned*)(self + 0x50), *(unsigned*)(self + 0x54),
        *(unsigned*)(self + 0x550), 0x15, *(unsigned*)(desc + 0x28))) < 0) {
        if (log_on(2, 3, 0)) log_msg(2, 3, 0, kFmt);
    }
    return hr;
}
