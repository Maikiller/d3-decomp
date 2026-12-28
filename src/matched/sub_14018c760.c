float f(float x)
{
    float v = -3600.f;
    if (x >= -3600.f) v = x < 3600.f ? x : 3600.f;
    if (!(v >= 0.f)) do { v += 360.f; } while (!(v >= 0.f));
    while (v > 360.f) v += -360.f;
    return v;
}
