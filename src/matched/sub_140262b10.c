extern char g_14162e630, g_1415e6d58;
extern void *g_1415e6d50;
extern int g_1413eea0c, g_1413eea08;
extern int sub_14019cd20(void *);
extern char **sub_1401983c0(void *);
extern void sub_1401ba4e0(void *, void *, void *);
extern void sub_1402635f0(void);
extern int sub_140701fe0(int);
extern void sub_140263180(void);
typedef void (*Set)(void *, int);
void sub_140262b10(void) {
    if (sub_14019cd20(&g_14162e630)) {
        char **obj = sub_1401983c0(&g_14162e630);
        (*(Set *)(*obj + 0x48))(obj, 0);
    }
    sub_1401ba4e0(&g_14162e630, g_1415e6d50, &g_1415e6d58);
    char **obj = sub_1401983c0(&g_14162e630);
    (*(Set *)(*obj + 0x48))(obj, 0x1);
    sub_1402635f0();
    g_1413eea0c = sub_140701fe0(0x780);
    g_1413eea08 = sub_140701fe0(0x331);
    sub_140263180();
}
