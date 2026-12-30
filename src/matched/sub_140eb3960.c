extern char g_140fc6ead[];
void sub_140171830(int,char *,int,int);
__declspec(noreturn) void sub_140176250(int);
void sub_140eb3960(char *p,void *value) {
    if (*(int *)(p+0x58) == 0x600df00d)
        *(void **)(p+0x50) = value;
    else {
        sub_140171830(0,g_140fc6ead,0x161,1);
        sub_140176250(1);
    }
}
