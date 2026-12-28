extern void *sub_1401c96b0(void);
extern int sub_1406ee570(void *);
extern int sub_1406ed180(int);
extern void *sub_140701fe0(int);
extern int sub_140261690(void);

void *sub_1401d0ed0(int x)
{
    if (!x && sub_1406ed180(sub_1406ee570(sub_1401c96b0()))) return sub_140701fe0(0x42b);
    return sub_140701fe0(sub_140261690() ? 0x42e : 0x42c);
}
