extern char *state;
#define scene (*(char **)(state + 0xb28))
int sub_1401c4df0(int key)
{
    int *p = (int *)scene;
    if (p && key != -1) { for (unsigned i = 0;
    i < 1;
    ++i) if (p[i] == key) return 1;
    } return 0;
}
