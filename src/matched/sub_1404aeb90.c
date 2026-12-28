extern char *g_6f5250;
extern int g_efe10, g_efe14;
extern char *f_1ba830(void *m, int id);
extern int f_3adca0(int id, int a, int b);
extern void f_3c5720(void *a, void *b);
extern void f_4afde0(void *a, void *b);
void f(int id, void *b, int type)
{
    void *m;
    char *o;
top:
    if (id != -1) {
        m = *(void **)(g_6f5250 + 0xa20);
        if (m && (o = f_1ba830(m, id == g_efe10 ? g_efe14 : id)) != 0) {
            if (type == 0) {
                type = 2;
                id = f_3adca0(id, 0, 0);
                goto top;
            }
            switch (type) {
            case 1: f_4afde0(o, b); break;
            case 2: f_4afde0(o, b); f_3c5720(o + 0x2a8, b); break;
            case 3: f_3c5720(o + 0x2a8, b); break;
            }
        }
    }
}
