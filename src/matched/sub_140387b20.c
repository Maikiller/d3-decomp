struct VB { virtual void VB_p0(); virtual void VB_p1(); virtual void VB_p2(); virtual void VB_p3(); virtual void VB_p4(); virtual void VB_p5(); virtual void VB_p6(); virtual void VB_p7(); virtual void VB_p8(); virtual void VB_p9(); virtual void VB_p10(); virtual long Lock(unsigned, unsigned, void**, unsigned); };
typedef long (*LK)(VB*, unsigned, unsigned, void**, unsigned);
struct Buf { int size; unsigned pos; char pad[8]; VB* vb; };
int log_on(int, int, int);
void log_msg(int, int, int, const char*, ...);
const char* err_str(long);
extern const char kFmt[];
void* f(void* self, Buf* b)
{
    void* r = 0;
    void* p = 0;
    LK lock = (*(LK**)b->vb)[11];
    long hr = lock(b->vb, 0, b->size & 0x7fffffff, &p, ((b->size >> 31) & 0x2000) + 0x800);
    if (hr) {
        if (log_on(2, 3, 0)) log_msg(2, 3, 0, kFmt, hr);
    } else r = p;
    b->pos = b->size & 0x7fffffff;
    return r;
}
