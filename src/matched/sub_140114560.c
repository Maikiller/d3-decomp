struct S { void *a, *b, *c; void (*fn)(void *); };
void sub_140114560(S *s) noexcept
{
    s->fn(s->c);
}
