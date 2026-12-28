extern unsigned (*g_140fc2668)(void);
extern unsigned g_14146dd60;
void **sub_14017db20(void **p)
{
    *(unsigned *)p = 0xffff;
    p[1] = p[2] = p[3] = 0;
    ((unsigned *)p)[8] = g_140fc2668();
    ++g_14146dd60;
    return p;
}
