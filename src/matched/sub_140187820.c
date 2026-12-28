extern "C" float sub_140188d20(void *);
struct V { float x, y, z, w; };
extern "C" int sub_140187820(void *a, unsigned char *out, void *s)
{
    V v = { sub_140188d20(s) * 2.549999952316284f, 0, 0, 0 };
    *out = (int)v.x;
    return 1;
}
