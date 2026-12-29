typedef void (*Fn)(void *);
void sub_1401ecd50(void *, void *);

void sub_1401eccf0(char *p)
{
    struct Vec { float x,y,z,w; } v = *(struct Vec *)(p + 0xa04);
    (*(Fn *)(*(char **)p + 0x40))(p);
    sub_1401ecd50(p, &v);
}
