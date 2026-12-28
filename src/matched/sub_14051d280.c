typedef struct { char p[0x14]; char s[0x14]; int id; int n; } R;
extern void *g_mgr;
extern char g_str[];
R *F1(void *g, int id, int z);
void F2(char *o, char *s, int n);
void F3(int id, char *s);
void F4(void *g, R **r);
void sub_14051d280(char *o, int id)
{
    if (id != -1) {
        R *r = F1(g_mgr, id, 0);
        F2(o, r->s, r->n);
        if (r->id != -1) F3(r->id, g_str);
        F4(g_mgr, &r);
    }
}
