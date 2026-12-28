extern char sub_140fc7078;
extern void (*sub_140fc1e20)(const void *, void *);
typedef struct { void *table; __int64 a, b; } Object;

Object *f(Object *dst, const Object *src)
{
    dst->table = &sub_140fc7078;
    dst->a = dst->b = 0;
    sub_140fc1e20(&src->a, &dst->a);
    return dst;
}
