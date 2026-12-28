typedef __int64 i64; typedef unsigned __int64 u64; typedef unsigned char u8; typedef unsigned int u32;
void *sub_1401ec070(void *o, void *p);
int sub_14051c840(void *o, void *x);
void sub_14019c710(void *p);
void **sub_140197c50(void);
void *sub_1401ba3b0(void);
struct Msg { int type; char p[0x14]; void *arg; };
int sub_14051d010(char *o, struct Msg *m)
{
    switch (m->type) {
    case 6:
    case 8:
        if (((int (*)(void *, void *))sub_1401ec070)(o, &m->arg) && sub_14051c840(o, m->arg)) {
            sub_14019c710(o + 0x30);
            return 1;
        }
        break;
    case 7:
        if (*sub_140197c50() == *(void **)(o + 0x30)) {
            sub_14019c710(sub_1401ba3b0());
            return 0;
        }
        break;
    case 5:
        if (*sub_140197c50() == *(void **)(o + 0x30))
            sub_14051c840(o, m->arg);
        break;
    }
    return 0;
}
