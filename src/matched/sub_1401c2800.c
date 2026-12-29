extern "C" unsigned long g_141707b10;
extern "C" void *(*g_140fc18f0)(unsigned long);
void *sub_1401c47b0(void *, int);
int sub_14076e730(void *, int);
struct Node { char pad[0x18]; int id; char pad1[0x30]; int value; char pad2[0x28]; Node *next; };
Node **sub_1404aaac0(void);
int sub_140740120(int);
int sub_1401c2800(int *p) {
    if (!p)
        return 0;
    int id = p[1];
    int v = 0;
    if (id != -1) {
        char *o = **(char ***)g_140fc18f0(g_141707b10);
        void **m = *(void ***)(o + 0x198);
        if (m) {
            void *u = sub_1401c47b0(*m, id);
            if (u) {
                v = sub_14076e730(u, 0xfffff509);
                goto done;
            }
        }
    }
    for (Node *n = *sub_1404aaac0(); n; ) {
        Node *cur = n;
        n = n->next;
        if (cur->id == p[0]) {
            v = cur->value;
            break;
        }
    }
done:
    return sub_140740120(v);
}
