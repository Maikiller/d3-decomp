typedef struct { int x, y; } I2;
typedef struct { float x, y; } F2;
void sub_1401e24b0(I2 *a, F2 *out);
typedef struct { char p0[0x4b0]; int x, y; char p1[0xc90-0x4b8]; float ox, oy, bx, by;
  char p2[0x120dc-0xca0]; float m00, m01; char p3[4]; float pad; } O;
typedef struct { char p[0x18]; int x, y; } A;
typedef struct { float m00, m01, m02, m10, m11; } M;
static __forceinline F2 xf(const M *m, F2 v) { F2 o; o.x = v.x * m->m00 + v.y * m->m10; o.y = v.x * m->m01 + v.y * m->m11; return o; }
void sub_14035b250(char *o, A *a)
{
    I2 d; F2 r;
    d.x = *(int*)(o+0x4b0) - a->x;
    d.y = *(int*)(o+0x4b4) - a->y;
    sub_1401e24b0(&d, &r);
    r = xf((M*)(o+0x120dc), r);
    r.x += *(float*)(o+0xc98);
    r.y += *(float*)(o+0xc9c);
    *(F2*)(o+0xc90) = r;
}
