extern int (*g_140fc1920)(void *, int);
int sub_140c9ede0(void *p)
{
    return g_140fc1920(p, -1) == -1 ? 0x1c : 0;
}
