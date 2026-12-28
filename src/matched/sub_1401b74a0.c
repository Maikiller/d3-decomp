struct V3 { float x, y, z; };
extern "C" V3 g_1413e0c60;
extern "C" void sub_140175490(void *, int);
struct O { char p0[0x108]; V3 v; char p1[0x1a0 - 0x114]; int f1a0; char p2[0x3c]; int f1e0, f1e4, f1e8, f1ec, f1f0, f1f4; };
extern "C" void sub_1401b74a0(void *unused, O *o)
{
    sub_140175490(o, 0x218);
    o->v.x = g_1413e0c60.x;
    o->v.y = g_1413e0c60.y;
    o->v.z = g_1413e0c60.z;
    o->f1a0 = 1;
    o->f1e0 = 0;
    o->f1e4 = 0x1e0;
    o->f1e8 = 0x1e;
    o->f1ec = 0x1e;
    o->f1f0 = 0x1e;
    o->f1f4 = 0x1e;
}
