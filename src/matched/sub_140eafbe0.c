extern void sub_140eafc80(const float *, const void *, float *);
int sub_140eafbe0(const float *s, const void *q, float *out)
{
    float t[3], dx, dy, dz;
    int r;
    sub_140eafc80(s, q, t);
    dx = s[0] - t[0]; dy = s[1] - t[1]; dz = s[2] - t[2];
    dx *= dx; dy *= dy; dz *= dz;
    r = dy + dx + dz <= s[3] * s[3];
    if (out) { out[0] = t[0]; out[1] = t[1]; out[2] = t[2]; }
    return r;
}
