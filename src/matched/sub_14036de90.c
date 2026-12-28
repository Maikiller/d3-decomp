typedef struct G { char p[8]; int id; } G;
extern G g_141672f90;
extern const int g_140fe5c04;
void sub_14036d8b0(G*);
void *sub_14073f020(int);
char *sub_14036fb10(void);
int sub_1401bd050(void*);
void sub_1401bc710(void*);
void sub_14036d8d0(G*, void*, void*, void*);
void sub_14036de90(void *a, char *b)
{
    void *x;
    sub_14036d8b0(&g_141672f90);
    x = sub_14073f020(*(int*)(b + 8));
    if (g_141672f90.id != g_140fe5c04 && sub_1401bd050(*(void**)(sub_14036fb10() + 0x28)) == g_141672f90.id)
        sub_1401bc710(*(void**)(sub_14036fb10() + 0x28));
    sub_14036d8d0(&g_141672f90, b, a, x);
}
