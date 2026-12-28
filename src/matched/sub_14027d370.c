extern int sub_140701fe0(int);
extern void sub_1403c8a20(int, char *);
extern void * sub_1401c4cc0(void);
extern void sub_1404a33f0(int, void **, int, void *);
extern char g_1413efe20;

void sub_14027d370(void)
{
    void *data;
    sub_1403c8a20(sub_140701fe0(0xf5), &g_1413efe20);
    data = 0;
    sub_1404a33f0(0xbc, &data, 8, sub_1401c4cc0());
}
