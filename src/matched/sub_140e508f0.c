/* 0x140e508f0 */
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
typedef unsigned long long u64;
typedef unsigned char u8;
#define SH(v,i) _mm_shuffle_ps(v,v,i)
typedef struct Node Node;
typedef struct Owner { void *a; Node *last; } Owner;
struct Node { char pad[0x18]; Node *prev; Node *next; Owner *owner; };
void sub_140e508f0(char *self, Node *n)
{
    Owner *o = n->owner;
    if (n == o->last) {
        if (n->next && n->next->owner == o) o->last = n->next;
        else o->last = 0;
    }
    if (n->prev) n->prev->next = n->next;
    if (n->next) n->next->prev = n->prev;
    if (n == *(Node **)(self + 0xc38)) *(Node **)(self + 0xc38) = n->next;
    n->prev = 0;
    n->next = 0;
    n->owner = 0;
}
