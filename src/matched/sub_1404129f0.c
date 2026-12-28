typedef struct { char pad[0xc58]; unsigned int f; } R;
extern int sub_14019cd20(void *p);
extern R *sub_140198150(void *p);

int sub_1404129f0(char *p)
{
    if (sub_14019cd20(p + 0xc88))
        return sub_140198150(p + 0xc88)->f & 1;
    return 1;
}
