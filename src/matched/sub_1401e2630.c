typedef struct V { float x, y, z, w; } V;
void sub_1401e39a0(V*); float sub_140eac2e0(V*); float sub_140eabfa0(V*);
void sub_1401e2630(float *in, float *out) {
    V r;
    sub_1401e39a0(&r);
    out[0] = ((float)in[0] - r.x) * 1600.0f / sub_140eac2e0(&r);
    out[1] = ((float)in[1] - r.y) * 1200.0f / sub_140eabfa0(&r);
}
