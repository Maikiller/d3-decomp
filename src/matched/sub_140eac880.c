struct V {
    float x, y, z;
    __forceinline V() {}
    __forceinline V(float a, float b, float c) : x(a), y(b), z(c) {}
    __forceinline V operator-(const V &o) const { return V(x - o.x, y - o.y, z - o.z); }
    __forceinline V operator*(float s) const { return V(x * s, y * s, z * s); }
    __forceinline V operator+(const V &o) const { return V(x + o.x, y + o.y, z + o.z); }
};
struct T { float q[4]; V p; float w; };
void sub_14018b8f0(const T *, const T *, float, T *);
void sub_140eac880(const T *a, const T *b, float t, T *out)
{
    sub_14018b8f0(a, b, t, out);
    out->p = (b->p - a->p) * t + a->p;
    out->w = (b->w - a->w) * t + a->w;
}
