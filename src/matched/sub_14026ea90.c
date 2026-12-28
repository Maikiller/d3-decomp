extern char *g;
int sub_14026ea90(unsigned *p, unsigned char *out)
{
    unsigned n = p[1];
    if (n) {
        float f = (float)(*(unsigned *)(g + 0x54) - p[0]) / (float)n;
        float t = 0.0f;
        volatile         unsigned char c;
        if (f >= 0.0f) t = f < 1.0f ? f : 1.0f;
        {
            float v[4] = { (1.0f - t) * 255.0f };
            int k;
            for (k = 0; k < 1; ++k) c = (unsigned char)(int)v[k];
        }
        *out = c;
        return c == 0;
    }
    *out = 0;
    return 1;
}
