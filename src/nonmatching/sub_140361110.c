struct G { char p0[0x28]; unsigned char *d; int w; int h; };
float sub_140361110(struct G *g)
{
    int h = g->h, c = 0, y;
    __int64 w = g->w, x;
    unsigned char *d = g->d;
    for (y = 0; y < h; y++) {
        for (x = 0; x < w; x++) if (d[x] == 0xff) c++;
        d += w;
    }
    { float fh = (float)h; float fw = (float)(int)w; return (float)c / (fh * fw); }
}
