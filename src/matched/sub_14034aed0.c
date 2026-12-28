extern float f_140fce4f4, f_140fe71e8, f_141048f00, f_141048efc, f_141048f0c, f_140fe681c;
float sub_14034aed0(float a)
{
    if (!(a >= f_140fce4f4))
        return a * f_140fe71e8;
    if (!(a >= f_140fe71e8))
        return (a - f_140fce4f4) * f_141048f00 + f_141048efc;
    return (a - f_140fe71e8) * f_141048f0c + f_140fe681c;
}
