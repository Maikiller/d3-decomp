typedef struct N { struct V *v; void *p; struct N *next; } N;
typedef struct V { char p[0x50]; float w; } V;
typedef struct { N *head; } H;
typedef struct { char p0[0x50]; float a50, a54, a58, a5c, a60, a64, a68, a6c, a70; char p1[0x98-0x74]; H *h; } S;
void sub_140eab0f0(S *s, float k)
{
    float sum = s->a50, m;
    N *n;
    for (n = s->h->head; n; n = n->next) sum += n->v->w;
    m = sum * k;
    s->a54 = m;
    s->a5c = s->a5c > sum ? s->a5c : sum;
    s->a60 = s->a60 > m ? s->a60 : m;
    s->a50 = 0;
    s->a68 = sum + s->a68;
    s->a6c = m + s->a6c;
    s->a70 = s->a58 + s->a70;
    s->a64 = s->a58 > s->a64 ? s->a58 : s->a64;
    s->a58 = 0;
}
