typedef void (*F)(void *, int);
void sub_140e304e0(char *p, char *e)
{
    for (; p != e; p += 0x60)
        (**(F **)p)(p, 0);
}
