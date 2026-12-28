struct LR { int pitch; void* bits; };
struct I { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual long Lock(unsigned, LR*, void*, unsigned); };
int log_on(int, int, int);
void log_msg(int, int, int, const char*, ...);
extern const char kFmt[];
int f(void* self, I* tex, unsigned level, void** bits, int* pitch, unsigned flags)
{
    unsigned d = (flags & 1) << 13;
    LR lr;
    long hr = tex->Lock(level, &lr, 0, (flags & 2) ? (d | 0x10) : d);
    if (hr < 0) {
        if (log_on(2, 3, 0)) log_msg(2, 3, 0, kFmt, tex, level, flags, hr);
        return 0;
    }
    *pitch = lr.pitch;
    *bits = lr.bits;
    return 1;
}
