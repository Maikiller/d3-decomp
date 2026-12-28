void mem_zero(void*, unsigned);
int log_on(int, int, int);
void log_msg(int, int, int, const char*, ...);
extern const char kFmt[], kN0[], kN1[], kN2[], kNd[];
struct P { unsigned a[13]; };
struct I { unsigned w, h; __int64 z; unsigned size; };
struct S { char pad[0x18]; P p; char pad2[0x1e0 - 0x18 - sizeof(P)]; I info; };
void f(S* self, const P* d)
{
    I* q = &self->info;
    mem_zero(q, 0x1c);
    self->p = *d;
    const char* n = kNd;
    q->w = self->p.a[8];
    q->h = self->p.a[9];
    q->z = 0;
    q->size = 0x1c;
    switch (self->p.a[1]) {
    case 0: n = kN0; break;
    case 1: n = kN1; break;
    case 2: n = kN2; break;
    }
    if (log_on(2, 3, 0)) log_msg(2, 3, 0, kFmt, self->p.a[8], self->p.a[9], n);
}
