typedef struct { int key; void *p; } E;
int sub_140189ae0(int key, const E *e)
{
    unsigned __int64 i;
    if (e && e->p) {
        i = 0;
        do {
            if (e[i].key == key)
                return 1;
            i++;
        } while (e[i].p);
    }
    return 0;
}
