extern int g_1413f1f00;
extern char g_141627cd0[];
void * sub_1401983c0(void *);
int sub_1404123c0(void) {
    g_1413f1f00 = -1;
    void *q = sub_1401983c0(g_141627cd0);
    return (*(int (**)(void *, int))((char *)*(void **)q + 0x48))(q, 0);
}
