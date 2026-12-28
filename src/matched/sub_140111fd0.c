extern void (*imp_140fc1a10)(void *);
void sub_140111fd0(void **p)
{
    if (*p) {
        imp_140fc1a10(*p);
        *p = 0;
    }
}
