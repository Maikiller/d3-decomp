extern float f_140fce4fc;
typedef struct { int l, t, r, b; } R;
void sub_140396900(float *o, unsigned int w, unsigned int h, R *rc)
{
    float sx = 1.0f / (float)w;
    float sy;
    o[0] = (float)(rc->r - rc->l) * sx;
    o[1] = (float)rc->l * sx;
    sy = 1.0f / (float)h;
    o[2] = (float)(rc->b - rc->t) * sy;
    o[3] = (float)rc->t * sy;
}
