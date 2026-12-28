extern char s_14107bc78[];
int sub_1406deb80(int, const char *);
typedef struct { char pad[0x50]; int k; char pad2[0x4c]; int id; } S;
int sub_1406fd430(S *s)
{
    if (s->id == -1) s->id = sub_1406deb80(s->k, s_14107bc78);
    return s->id;
}
