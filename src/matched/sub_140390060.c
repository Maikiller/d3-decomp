struct Desc { int a[11]; };
struct Tex { virtual void Tex_p0(); virtual void Tex_p1(); virtual void Tex_p2(); virtual void Tex_p3(); virtual void Tex_p4(); virtual void Tex_p5(); virtual void Tex_p6(); virtual void Tex_p7(); virtual void Tex_p8(); virtual void Tex_p9(); virtual void Desc_(Desc*); };
int log_on(int, int, int);
void log_msg(int, int, int, const char*, ...);
extern const char kFmt[];
void f(Tex* t)
{
    Desc d;
    t->Desc_(&d);
    if (log_on(2, 3, 0))
        log_msg(2, 3, 0, kFmt, d.a[0], d.a[1], d.a[2], d.a[3], d.a[4], d.a[8], d.a[9], d.a[10]);
}
