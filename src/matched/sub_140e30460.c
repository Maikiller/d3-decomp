struct S {
    char off; void (*f)(void *); void *arg;
};
extern "C" void sub_140e30460(S *t) noexcept
{
    if (!t->off)
        t->f(t->arg);
}
