typedef struct { float x, y, z; } V;
typedef struct Obj { int (**vt)(struct Obj *, int); } Obj;
extern char *f_1ba830(void *m, int id);
extern int g_efe10, g_efe14;
struct Map { __forceinline char *get(int id) { return f_1ba830(this, id == g_efe10 ? g_efe14 : id); } };
struct Game { char p[0xa20]; Map *map; };
extern Game *g_game;
extern int f_3ac440(int a, float b, float c, void *d, int e, int f, int g);
extern void f_52c1a0(int a, int b, int c);
int f(Obj *o, void *unused, int v, void *d, char *p5, V *p6)
{
    char *p;
    int id = f_3ac440(o->vt[0x18 / 8](o, -1), 1.0f, 2.0f, d, 0, 0, -1);
    p = 0;
    if (id) {
        if (id != -1) {
            Game *g = g_game;
            if (g->map)
                p = g->map->get(id);
        }
        *(int *)(p + 0x84) = v;
        *(V *)(p + 0x498) = *p6;
        f_52c1a0(id, 0x1f, *(int *)(p5 + 0xa4));
    }
    return id;
}
