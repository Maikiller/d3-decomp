extern void (*g_140fc1920)(char *, int), (*g_140fc1a10)(char *);
void sub_140c15800(char **p) {
    g_140fc1920(*p, -1);
    g_140fc1a10(*p);
    *p = 0;
}
