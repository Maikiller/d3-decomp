typedef struct { void *value, *type; } Pair;
extern int sub_140ae2ac0(void *, Pair *, void *);

int sub_140ae4310(void *p, void *value, void **type, void *arg)
{
    Pair pair = {value, *type};
    return sub_140ae2ac0(p, &pair, arg);
}
