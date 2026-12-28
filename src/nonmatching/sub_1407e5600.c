typedef struct { float x, y; } V;
typedef struct { char p[0x2e0]; float x, y; char q[8]; float r; } O;
int sub_1407e5600(void *u, V *a, V *b, float e, O *o)
{
    if (o->r > 11.0f) {
        float bx = b->x;
        float ax = a->x;
        float dx = bx - ax;
        float dy = b->y - a->y;
        if (!(dy * dy + dx * dx > 900.0f)) {
            float lim = o->r + e;
            float ox = o->x;
            float ex = ox - ax;
            float oy = o->y;
            float ey = oy - a->y;
            lim += 1e-06f;
            lim *= lim;
            if (ey * ey + ex * ex >= lim) {
                float fy = oy - b->y;
                float fx = ox - bx;
                return lim > fy * fy + fx * fx;
            }
        }
    }
    return 1;
}
