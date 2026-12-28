extern void *g_1418098c0;
extern void sub_1409c5f30(void);
void *sub_1409c5a40(void)
{
    if (!g_1418098c0)
        sub_1409c5f30();
    return g_1418098c0;
}
