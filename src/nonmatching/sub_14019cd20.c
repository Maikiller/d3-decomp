struct N { struct N *next; __int64 key; __int64 val; };
struct T { unsigned int mask; char pad[0xc]; struct N **b; };
struct G { char pad[0xb08]; struct T **t; };
extern struct G *g_19cd20;
extern __int64 *sub_1401ba3b0(void);
extern unsigned int sub_140192420(__int64 *);
int sub_14019cd20(__int64 *a)
{
    __int64 *e = sub_1401ba3b0();
    __int64 k = *a;
    if (k != *e) {
        if (g_19cd20 && g_19cd20->t) {
            struct T *t = *g_19cd20->t;
            __int64 tmp = k;
            unsigned __int64 h = sub_140192420(&tmp);
            struct N *n = t->b[h & t->mask];
            while (n) {
                if (n->key == k) goto found;
                n = n->next;
            }
            goto none;
        found:
            if (!n) goto none;
            if (!n->val) goto none;
            return 1;
        }
    }
none:
    return 0;
}
