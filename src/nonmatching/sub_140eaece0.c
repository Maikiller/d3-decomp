struct V {
    float x, y, z;
    __forceinline V() {}
    __forceinline V(float a, float b, float c) : x(a), y(b), z(c) {}
    __forceinline V operator*(float s) const { return V(x * s, y * s, z * s); }
    __forceinline V operator+(const V &o) const { return V(x + o.x, y + o.y, z + o.z); }
};
struct Ray { V o; V d; float len; };
int sub_140eaf6f0(const Ray *, const void *, float *);
extern float g_14120b96c;
int sub_140eaece0(const Ray *r, const void *b, float *t, V *out)
{
    if (sub_140eaf6f0(r, b, t)) {
        float s = *t;
        if (!(s >= g_14120b96c + r->len)) {
            if (out) *out = r->d * s + r->o;
            return 1;
        }
    }
    return 0;
}
