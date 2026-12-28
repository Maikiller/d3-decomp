extern unsigned int sub_140189c10(void *);
float sub_140394e30(void *r, float base, float var)
{
    if (var == 0.0f) return base;
    return (float)sub_140189c10(r) * 2.3283064e-10f * var + base;
}
