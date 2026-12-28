extern char g_140fc8048;
extern void sub_1401209a0(void *);
extern char g_1401295c0;
extern void * g_1413de4d8;
extern void sub_1401208a0(void *, void *);
extern char g_140fc7038;
extern void sub_140120580(void *, void *);
extern char g_140fb8fa0;
extern void sub_140c71174(void *);

void sub_14002c4a0(void)
{
    sub_1401209a0(&g_140fc8048);
    sub_1401208a0(g_1413de4d8, &g_1401295c0);
    sub_140120580(&g_140fc7038, &g_140fc8048);
    sub_140c71174(&g_140fb8fa0);
}
