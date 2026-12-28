typedef struct { int id; void *p; int n; } E;
void sub_1407425c0(E *a)
{
    int i;
    for (i = 0; i < 22; i++) {
        a[i].id = i;
        a[i].p = 0;
        a[i].n = 0;
    }
}
