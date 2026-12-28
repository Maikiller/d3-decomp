typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
int sub_1406ee100(void); typedef struct { int a, b; } E; extern E g_t[];
void sub_140171830(int, const char*, int, int); __declspec(noreturn) void sub_140176250(int);
int sub_1406ee110(int id)
{
    int i, n = sub_1406ee100();
    for (i = 0; i < n; i++)
        if (g_t[i].a == id) return i;
    sub_140171830(0, "", 0x19b, 1);
    sub_140176250(1);
}
