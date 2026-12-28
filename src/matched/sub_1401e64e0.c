typedef void (*CB)(void *);
typedef struct { CB a; void *b; CB c; } V;
typedef struct { void *u; V *v; int id; int pad; unsigned char f; char p2[0x17]; char data[8]; } O;
extern char g_str[];
void F(int id, char *s);
int sub_1401e64e0(O *o, int *t)
{
    switch (*t) {
    case 8:
        if (o->f & 4) {
            F(o->id, g_str);
            if (o->v && o->v->a) o->v->a(o->data);
        }
        break;
    case 0:
        if (o->v && o->v->c) o->v->c(o->data);
        break;
    }
    return 0;
}
