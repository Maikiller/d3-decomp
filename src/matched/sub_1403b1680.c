typedef struct N { int id; int p; void* q; struct N* next; } N;
typedef struct { int a; int idx; int type; } I;
extern I* sub_1403c52f0(int);
extern void* sub_1401ba830(void*, int);
extern unsigned char* qword_1416f5250;
extern int dword_1413efe10, dword_1413efe14;
void sub_1403b1680(unsigned char* o, int v)
{
    N* n;
    *(int*)(o + 0x2e0) = v;
    if (v != -1) {
        n = *(N**)(o + 0x2a8);
        while (n) {
            int id = n->id;
            I* i;
            n = n->next;
            i = sub_1403c52f0(id);
            if (i->type == 1) {
                int d = i->idx;
                if (d != -1) {
                    void* g = *(void**)(qword_1416f5250 + 0xa20);
                    if (g) {
                        unsigned char* r;
                        if (d == dword_1413efe10)
                            d = dword_1413efe14;
                        r = (unsigned char*)sub_1401ba830(g, d);
                        if (r)
                            *(int*)(r + 0x2e0) = v;
                    }
                }
            }
        }
    }
}
