extern unsigned int sub_140189c10(void *);
typedef struct { char p[0x20]; unsigned f; } P;
float sub_140744930(float base, float var, void *u, void *r, P *p)
{
    if (p) {
        unsigned f = p->f;
        float v;
        if (f & 2) return base + var;
        if (f & 4) return base;
        v = (float)sub_140189c10(r) * 2.3283064e-10f * var + base;
        f = p->f;
        if (f & 0x10) return base + var;
        if (f & 8) return base;
        return v;
    }
    return (float)sub_140189c10(r) * 2.3283064e-10f * var + base;
}
