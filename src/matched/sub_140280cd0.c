extern int * sub_140197fb0(char *);
extern void * sub_14019f5f0(void);
extern void sub_1401a38e0(void *, float);
extern void sub_140190270(void);
extern char g_1414ee6e0;
extern float g_140fd1ad8;
extern float g_140fce4f4;

void sub_140280cd0(void)
{
    float value = sub_140197fb0(&g_1414ee6e0)[666] * g_140fd1ad8 + g_140fce4f4;
    sub_1401a38e0(sub_14019f5f0(), value);
    sub_140190270();
}
