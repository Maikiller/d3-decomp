float sub_1400033b0(float x, const float *p, float *state)
{
    float y = x * p[0] + *state + 0.0f;
    *state = y * p[1] + x + 0.0f;
    return y;
}
