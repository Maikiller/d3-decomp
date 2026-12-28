struct VB { virtual void VB_p0(); virtual void VB_p1(); virtual void VB_p2(); virtual void VB_p3(); virtual void VB_p4(); virtual void VB_p5(); virtual void VB_p6(); virtual void VB_p7(); virtual void VB_p8(); virtual void VB_p9(); virtual void VB_p10(); virtual long Lock(unsigned, unsigned, void**, unsigned); };
typedef long (*LK)(VB*, unsigned, unsigned, void**, unsigned);
struct Buf { int size; unsigned pos; char pad[8]; VB* vb; };
int log_on(int, int, int);
void log_msg(int, int, int, const char*, ...);
const char* err_str(long);
extern const char kFmt[];
void* f(void* self, Buf* b, unsigned n, unsigned* off)
{
    int disc = 0;
    unsigned flags = 0x800;
    unsigned pos = b->pos;
    int sz = b->size;
    if (pos + n > (unsigned)(sz & 0x7fffffff)) { disc = 1; b->pos = 0; pos = 0; }
    if (sz < 0) { flags = 0x1800; if (disc) flags = 0x2800; }
    void* p = 0;
    long hr = (*(LK**)b->vb)[11](b->vb, pos, n, &p, flags);
    *off = b->pos;
    if (hr) {
        if (log_on(2, 3, 0)) log_msg(2, 3, 0, kFmt, hr);
        b->pos += n;
        return 0;
    }
    b->pos += n;
    return p;
}
