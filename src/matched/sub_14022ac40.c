typedef struct { int a, b; } Id;
int F(char *o);
void sub_14022ac40(char *o, int i, Id *v)
{
    Id *arr = (Id *)(o + 0xc78);
    if (arr[i].a != v->a || arr[i].b != v->b) {
        arr[i] = *v;
        if (i == F(o)) *(Id *)(o + 0x4c4) = arr[i];
    }
}
