struct N { struct N *next; char p[0x38]; __int64 k; };
struct It { struct N *cur; struct N **b; struct N **e; };
struct K { char p[0x38]; __int64 k; };
struct It sub_140dffca0(struct It *it, struct It *end, struct K *key)
{
    struct N *c = it->cur;
    struct N *stop = end->cur;
    if (c != stop) {
        __int64 k = key->k;
        do {
            struct N *n;
            if (c->k == k) break;
            n = c;
            if (it->cur) { n = it->cur->next; it->cur = n; c = n; }
            if (!n) {
                for (it->b++; it->b < it->e; it->b++) {
                    it->cur = *it->b;
                    if (it->cur) break;
                }
                c = it->cur;
            }
        } while (c != stop);
    }
    return *it;
}
