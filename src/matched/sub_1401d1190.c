char *F1(int id);
int F2(void *p, void *s);
void F3(void *p, void *s);
void F4(int id, void *p);
void sub_1401d1190(int id, void *s)
{
    char *p = F1(id);
    if (!F2(p + 8, s)) {
        F3(p + 8, s);
        F4(id, p);
    }
}
