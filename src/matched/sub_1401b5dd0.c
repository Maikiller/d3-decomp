extern void *g_1416f15c8;
extern void (*g_140fc1d90)(void *);
void sub_140190fb0(void);

void sub_1401b5dd0(void)
{
    if (g_1416f15c8) {
        sub_140190fb0();
        g_140fc1d90(g_1416f15c8);
        g_1416f15c8 = 0;
    }
}
