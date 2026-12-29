extern void sub_140286b70(void *,void *,int *);
extern float g_140fd1ad8;
float sub_140289ac0(void *p, void *q) {
    int n = 0;
    sub_140286b70(p, q, &n);
    return (float)n * g_140fd1ad8;
}
