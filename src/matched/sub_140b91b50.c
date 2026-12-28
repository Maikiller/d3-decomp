extern void g_target(void *);
void sub_140b91b50(void *a)
{
    *((char *)a + 0x40) = 5; g_target(a);
}
