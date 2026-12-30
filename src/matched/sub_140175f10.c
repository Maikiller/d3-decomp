typedef struct { int x[4]; } Data;
extern Data g_14146dd28;
extern int g_1413e02a8;
extern char g_14146dd10,g_14146dd18;
extern int (*g_140fc1918)(void);
void sub_140120350(void *);
void sub_140120390(void *);
int sub_140175f10(Data *p) {
    g_14146dd28 = *p;
    g_1413e02a8 = g_140fc1918();
    sub_140120350(&g_14146dd10);
    sub_140120390(&g_14146dd18);
    return 1;
}
