struct Node { void *owner; Node(void *, int, void *); };
extern "C" void sub_14049ebc0(void *, void *, int, int, void *);
Node::Node(void *p, int count, void *value)
{
    sub_14049ebc0(this, p, count, count, value);
}
