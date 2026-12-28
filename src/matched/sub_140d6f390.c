typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64;
typedef struct { long x, y; } V;
typedef struct { short nc; short np; V *pts; } O;
void sub_140d6f390(O *o, long dx, long dy) {
    unsigned short n;
    V *v;
    if (!o) return;
    v = o->pts;
    for (n = 0; n < o->np; n++) {
        v->x += dx;
        v->y += dy;
        v++;
    }
}
