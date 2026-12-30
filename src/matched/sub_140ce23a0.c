extern void *g_1414150b0;
extern char g_141199420[];
void sub_140c99f70(void *);
void sub_140c7a7e0(void *, void *, char *, int);
int sub_140ce23a0(char *obj) {
    sub_140c99f70(obj + 0x18);
    sub_140c7a7e0(*(void * *)((char *)g_1414150b0 + 0xd8), obj, g_141199420, 0x3d);
    return 0;
}
