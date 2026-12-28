extern float f_140fd3a54;
extern float f_140fcd918;
float sub_1407ddf70(float a, int b)
{
    float s;
    a = a > 0.0f ? a : 0.0f;
    s = (float)b * f_140fd3a54 + a;
    if (s > f_140fcd918)
        return a / s;
    return 0.0f;
}
