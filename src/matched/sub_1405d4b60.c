struct E { int type; unsigned int time; float dur; unsigned int color; };
struct V { E *data; unsigned long long n; };
V *sub_1404cd300(unsigned int *, unsigned int);
void sub_1405d4b60(unsigned int *out, unsigned int t)
{
    V *v = sub_1404cd300(out, t);
    for (E *e = v->data; e != v->data + v->n; e++) {
        float x = (float)(t - e->time) * 0.001f;
        if (!(x > e->dur) && (!e->type || e->type == 1)) {
            out[0] = e->color; out[1] = e->color; out[2] = e->color; out[3] = e->color; out[4] = e->color;
        }
    }
}
