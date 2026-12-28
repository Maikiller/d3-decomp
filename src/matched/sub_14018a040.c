typedef struct { void *vt; void *data; __int64 limit; __int64 pos; } S;
void sub_14018a040(S *s, void *data, __int64 n)
{
    s->data = data;
    s->limit = n * 8;
    s->pos = 0;
}
