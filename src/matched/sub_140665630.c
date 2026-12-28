struct N { struct N *next; char p[0xc]; int k; };
struct It { struct N *cur; struct N **b; struct N **e; };
struct It sub_140665630(struct It *it, struct It *end, int *key)
{
    struct N *stop = end->cur;
    struct N *c = it->cur;
    if (c != stop) {
        int k = *key;
        do {
            if (c->k == k) break;
            it->cur = c->next;
            c = it->cur;
            if (!c) {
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
