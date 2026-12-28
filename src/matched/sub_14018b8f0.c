typedef struct { float v[4]; } Q;
struct E {};
void sub_14018c1b0(const Q *, const Q *, Q *);
void sub_14018c0d0(Q *, struct E, float);
void sub_14018b8f0(const Q *a, const Q *b, float t)
{
    Q tmp;
    struct E e;
    sub_14018c1b0(a, b, &tmp);
    sub_14018c0d0(&tmp, e, t);
}
