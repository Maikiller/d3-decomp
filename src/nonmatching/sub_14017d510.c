extern float sub_14017d990(float);
extern float g_140fce508;
float sub_14017d510(float x)
{
    if (x < 0.0f) return g_140fce508 - sub_14017d990(-x);
    return sub_14017d990(x);
}
