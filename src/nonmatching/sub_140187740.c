struct B { char *sub_14017dce0(); int sub_14017dcd0(const char *); };
extern "C" __declspec(dllimport) double atof(const char *);
struct V { float x, y, z, w; };
extern "C" void sub_140187740(void *a, void *b, unsigned char *out, B *s)
{
    V v = { (float)atof(s->sub_14017dce0()) * 2.549999952316284f, 0, 0, 0 };
    *out = (int)v.x;
}
