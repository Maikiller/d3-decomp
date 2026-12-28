extern void (*imp_140fc2100)(void *);
void sub_14092de60(void **p)
{
    if (*p) {
        imp_140fc2100(*p);
        *p = 0;
    }
}
