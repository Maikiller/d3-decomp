float f(float x)
{
    float v = -50.265484f;
    if (x >= -50.265484f) v = x < 50.265484f ? x : 50.265484f;
    if (!(v >= 0.f)) do { v += 6.2831855f; } while (!(v >= 0.f));
    while (v > 6.2831855f) v += -6.2831855f;
    return v;
}
