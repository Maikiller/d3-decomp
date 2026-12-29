extern void sub_140c389c0(void*);

void sub_140c397e0(void **p)
{
    if (p && *p) { *(void **)((char *)*p + 0x30) = 0;
    sub_140c389c0(*p);
    *p = 0;
    };
}
