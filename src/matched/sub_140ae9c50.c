void *sub_140b178e0(void *, void *);
void sub_140ae9c50(void *p, char *q)
{
    if (!*(void **)(q + 0x20))
        *(void **)(q + 0x20) = sub_140b178e0(p, q);
}
