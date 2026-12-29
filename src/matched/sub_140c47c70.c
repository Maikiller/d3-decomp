extern void *g_140fc2488;
extern int sub_140c486a0(void *,void *,const char *,char *);
int sub_140c47c70(void *p, const char *fmt, ...) {
    return sub_140c486a0(p, g_140fc2488, fmt, (char *)(&fmt + 1));
}
