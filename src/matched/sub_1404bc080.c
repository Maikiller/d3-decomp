typedef __int64 i64;
i64 sub_1401dad00(int *e);
i64 *sub_140197f30(void);
i64 *sub_1401ba3b0(void);
int sub_1401c4d60(void);
void *sub_1401ba830(void *a, int id);
i64 sub_1401d9400(void *a, int b);
extern char *qword_1416f5250;
extern int dword_1413efe10, dword_1413efe14;
i64 sub_1404bc080(char *o, int *e)
{
    switch (*e) {
    case 6: {
        i64 *a = sub_140197f30();
        if (*a != *sub_1401ba3b0() && *(int*)(o+0xa44)) {
            int id = sub_1401c4d60();
            if (id != -1) {
                void *m = *(void**)(qword_1416f5250+0xa20);
                if (m) {
                    void *r;
                    if (id == dword_1413efe10) id = dword_1413efe14;
                    r = sub_1401ba830(m, id);
                    if (r) return sub_1401d9400(r, *(int*)(o+0xf58));
                }
            }
        }
        break;
    }
    case 0x10:
        return sub_1401dad00(e);
    }
    return 0;
}
