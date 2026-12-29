struct Entry { int id; const char *name; };
extern "C" const char *g_1413fc958, *g_1413fc968, *g_1413fc978, *g_1413fc988, *g_1413fc998;
extern "C" Entry g_1417083d0[6];
int sub_140189aa0(const char *);
void sub_14005d870(void) {
    g_1417083d0[0].id = sub_140189aa0(g_1413fc958);
    g_1417083d0[0].name = g_1413fc958;
    g_1417083d0[1].id = sub_140189aa0(g_1413fc968);
    g_1417083d0[1].name = g_1413fc968;
    g_1417083d0[2].id = sub_140189aa0(g_1413fc978);
    g_1417083d0[2].name = g_1413fc978;
    g_1417083d0[3].id = sub_140189aa0(g_1413fc988);
    g_1417083d0[3].name = g_1413fc988;
    g_1417083d0[4].id = sub_140189aa0(g_1413fc998);
    g_1417083d0[4].name = g_1413fc998;
    g_1417083d0[5].id = 0;
    g_1417083d0[5].name = 0;
}
