extern int sub_14019cd20(char *);
extern char * sub_1401983c0(char *);
extern char g_141529150;
extern int g_141642fc8;

int sub_14027e380(void)
{
    if (sub_14019cd20(&g_141529150) && (sub_1401983c0(&g_141529150)[24] & 4))
        return g_141642fc8;
    return -1;
}
