struct N { void *a; void *b; };
extern "C" void sub_140d6cb10(void *);
extern "C" void sub_140d6c1d0(void *);
extern "C" void sub_140175470(void *, int);
extern "C" void sub_1405d8130(N **pp)
{
    if (*pp) {
        sub_140d6cb10((*pp)->b);
        sub_140d6c1d0((*pp)->a);
        sub_140175470(*pp, 0x30);
        *pp = 0;
    }
}
