typedef struct Item Item;
typedef struct { void *reserved[3]; void (*release)(Item *); } Methods;
struct Item { Methods *methods; };
typedef struct { Item **data; int count; } Stack;

void sub_14029c1e0(Stack *stack, void *a, void *b, void *c, void *d)
{
    Item *item = stack->data[--stack->count];
    item->methods->release(item);
}
