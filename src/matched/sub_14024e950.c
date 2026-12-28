extern int sub_14024dd40(void);
extern int sub_14024dac0(int);
extern void sub_14024e7d0(int, int);

void sub_14024e950(void)
{
    int id = sub_14024dd40();
    if (id != -1 && sub_14024dac0(id))
        sub_14024e7d0(id, 0);
}
