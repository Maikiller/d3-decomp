typedef struct Node Node;
struct Node { void *data; Node *next, *prev; void *owner; };
extern void sub_14017b720(void *, Node *);
void sub_140179a40(Node *p)
{
    if (p->owner) sub_14017b720(p->owner, p);
    if (p->next) {
        *(Node **)p->prev = p->next;
        p->next->next = p->prev;
        p->next = 0;
        p->prev = 0;
    }
}
