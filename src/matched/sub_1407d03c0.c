typedef struct { char p[0x2c]; float f2c; } Inf;
typedef struct { Inf *inf; char p[0x20]; float r; int x; int y; float fx; float fy; } Obj;
typedef struct { int x, y; float fx, fy; } Pt;
int sub_1407d03c0(Obj *o, Pt *p)
{
    if (p->y == o->y && p->x == o->x) return 1;
    if (o->inf->f2c > 1e-06f) {
        float dx = o->fx - p->fx;
        float dy = o->fy - p->fy;
        return dy * dy + dx * dx < o->r;
    }
    return 0;
}
