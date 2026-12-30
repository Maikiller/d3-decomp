extern char * g_14146d090[];
extern char * (*g_140fc2270)(int);
char * sub_14017ba10(char *);
char * sub_1401710a0(int i) {
    if (!g_14146d090[i])
        g_14146d090[i] = sub_14017ba10(g_140fc2270(0x1c8));
    return g_14146d090[i];
}
