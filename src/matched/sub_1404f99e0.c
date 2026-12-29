extern void *sub_1403a1270(void);

void sub_1404f99e0(void *p)
{
    *(int *)p = 0;
    *(int *)((char *)p + 4) = 0;
    void *obj = *(void **)((char *)sub_1403a1270() + 0x20);
    struct Pair { int x, y; } pair;
    (*(void (**)(void *, struct Pair *))((char *)*(void **)obj + 0x18))(obj, &pair);
    (*(int *)((char *)p + 0x8)) = pair.x;
    (*(int *)((char *)p + 0xc)) = pair.y;
}
