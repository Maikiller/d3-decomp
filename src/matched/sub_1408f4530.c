float __cdecl sqrtf(float);
#pragma intrinsic(sqrtf)
int sub_1408f4530(const float *p, const float *dir, const float *c, float *t)
{
    float x = p[0] - c[0];
    float y = p[1] - c[1];
    float rad = c[2];
    float b = y * dir[1] + x * dir[0];
    float cc = y * y + x * x - rad * rad;
    float disc, r;
    if (cc > 0.0f && b > 0.0f)
        return 0;
    disc = b * b - cc;
    if (!(disc >= 0.0f))
        return 0;
    r = -b - sqrtf(disc);
    *t = r;
    if (!(r >= 0.0f))
        *t = 0.0f;
    return 1;
}
