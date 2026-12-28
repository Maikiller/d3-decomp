double __cdecl fabs(double);
#pragma intrinsic(fabs)
extern float f_140fce504, f_140fce51c, f_140fce4fc, f_1412046f0, f_140fce508;
float sub_140e708d0(float y, float x)
{
    float z, r;
    if (x == 0.0f) {
        if (y > 0.0f) return f_140fce504;
        if (y == 0.0f) return 0.0f;
        return f_140fce51c;
    }
    z = y / x;
    if ((float)fabs(z) < f_140fce4fc) {
        r = z / (z * f_1412046f0 * z + f_140fce4fc);
        if (x < 0.0f) {
            if (y < 0.0f)
                return r - f_140fce508;
            return r + f_140fce508;
        }
    } else {
        r = f_140fce504 - z / (z * z + f_1412046f0);
        if (y < 0.0f)
            return r - f_140fce508;
    }
    return r;
}
