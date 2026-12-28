struct I{void* p; int used;};
struct E{struct I* items; int n; int used; int peak; int pad;};
extern struct E d_1413f7480[];
void* sub_140596410(int id){
  struct E* e; int i; __int64 k, n;
  if(id == -1) return 0;
  i = 0;
  e = &d_1413f7480[id];
  if(e->n > 0){
    n = e->n; k = 0;
    do{
      if(!e->items[k].used){ e->items[i].used = 1; e->used++; return e->items[i].p; }
      i++; k++;
    }while(k < n);
  }
  e->used++;
  if(e->used > e->peak) e->peak = e->used;
  return (void*)-1;
}
