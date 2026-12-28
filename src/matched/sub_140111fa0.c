extern void *g_1414645d8;
char sub_140111f70(void *);
char sub_140111fa0(void)
{
    if (g_1414645d8) {
        char r = sub_140111f70(g_1414645d8);
        g_1414645d8 = 0;
        return r;
    }
    return 0;
}
