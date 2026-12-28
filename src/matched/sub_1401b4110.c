typedef struct { int a; float x, y, z; } R;
typedef struct { char pad[0x40]; R r; } E;
typedef struct { char pad[0x218]; E *arr; } S;
void sub_1401b4110(R *ret, const S *s, unsigned i)
{
    const R *r = &s->arr[i].r;
    float z = *(volatile const float *)&r->z, y = *(volatile const float *)&r->y, x = *(volatile const float *)&r->x;
    int a = r->a;
    ret->x = x; ret->y = y; ret->z = z; ret->a = a;
}
