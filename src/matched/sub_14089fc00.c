typedef unsigned __int64 u64; typedef unsigned int u32; typedef unsigned char u8;
typedef unsigned int u32;
typedef struct { char p[0x18]; float x0, y0, x1, y1; } E;
typedef struct { char p[0x78]; u32 n; u32 pad; E* c[1]; } N;
u32 sub_14089fc00(N* a, float* mn, float* mx, E** out){
    u32 i, k = 0;
    for (i = 0; i < a->n; i++) {
        E* e = a->c[i];
        if (mx[0] >= e->x0 && e->x1 >= mn[0] && !(e->y0 > mx[1]) && e->y1 >= mn[1])
            out[k++] = e;
    }
    return k;
}


