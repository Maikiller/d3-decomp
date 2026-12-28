extern void **device;
typedef void (*Method)(void *, void *, int, int);
void sub_14018d6e0(void **p, int x, int y)
{
    (*(Method **)device)[58](device, *p, x, y);
}
