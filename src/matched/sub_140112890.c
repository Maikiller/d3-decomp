extern unsigned int (*imp_140fc1918)(void *);
typedef struct { void *a; unsigned int t; } S;
void sub_140112890(S *s)
{
    s->t = imp_140fc1918(s);
}
