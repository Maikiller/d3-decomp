extern void *sub_1405003a0(void *);
extern int sub_140546640(void *, int);
extern void sub_1402eef90(void);
extern void sub_1402efc20(void);
extern void sub_1402efa60(void);

void sub_1402eb1e0(void *p, int id)
{
    void *obj = sub_1405003a0(p);
    sub_140546640(obj, id);
    sub_1402eef90();
    sub_1402efc20();
    sub_1402efa60();
}
