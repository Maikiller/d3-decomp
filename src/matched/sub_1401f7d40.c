struct Field { void *owner; char data[40]; ~Field(); };
struct Node { void *key; Field value; Node(void *, void **); };
extern "C" void sub_14017b820(void *, void *, void *);

Node::Node(void *k, void **args) : key(k)
{
    sub_14017b820(value.data, args[0], args[1]);
}
