// unlink de no de lista intrusiva em b+0x428 (fica auto-apontado). flags: /O2 /GS-
typedef struct Node { struct Node* next; struct Node* prev; } Node;
int sub_140cbed60(void* a, char* b){
  Node* n = (Node*)(b + 0x428);
  n->prev->next = n->next;
  n->next->prev = n->prev;
  n->prev = n;
  n->next = n;
  return 0;
}
