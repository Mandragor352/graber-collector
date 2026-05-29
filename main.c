#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>  


typedef struct Object{
    bool marked;
    struct Object* next;
    struct Object** refs;
    size_t ref_count;
}Object;
    
Object* heap = NULL;

Object* alloc(size_t ref_count){
    Object* object = malloc(sizeof(Object));
    
    object->marked = false;
    object->ref_count = ref_count;
    
    object->refs = calloc(ref_count, sizeof(Object*));
    
    object->next = heap;
    heap = object;

    return object;
}

Object* roots[1024];
size_t root_count = 0;

void add_root(Object* object){
    roots[root_count++] = object;
}

void mark(Object* object){
    if (!object || object->marked){
        return;
    }

    object->marked = true;

    for (size_t i = 0; i < object->ref_count; i++){
        mark(object->refs[i]);
    }
}

void mark_all() {
    for(size_t i = 0; i < root_count; i++){
        mark(roots[i]);
    }
}

void sweep(){
    Object** object = &heap;
    while (*object) {
        if(!(*object)->marked){
            Object* dead = *object;
            *object = dead->next;
            free(dead->refs);
            free(dead);
        } else {
            (*object)->marked = false;
            object = &(*object)->next;
        }
    }
}

void collect(){
    mark_all();
    sweep();
}

void print_heap(){
    Object* cur = heap;
    printf("heap: \n");

    while(cur) {
        printf("object: %p , marked: %d , refs: %zu \n",
            (void*)cur,
            cur->marked,
            cur->ref_count);
        cur = cur->next;
    }
    
}

int main() {
    Object* a = alloc(2);
    Object* b = alloc(1);
    Object* c = alloc(0);
    Object* d = alloc(1);
    Object* e = alloc(0);
    Object* f = alloc(1);

    a->refs[0] = b;
    a->refs[1] = c;

    b->refs[0] = d;

    d->refs[0] = e;

    f->refs[0] = f;

    add_root(a);   
    add_root(f);

    printf("=== BEFORE GC ===\n");
    print_heap();


    collect();

    printf("\n=== AFTER 1st GC ===\n");
    print_heap();

    root_count = 0;
    add_root(f); 

    printf("\n=== BEFORE 2nd GC ===\n");
    print_heap();

    collect();

    printf("\n=== AFTER 2nd GC ===\n");
    print_heap();

    root_count = 0; 
    collect();

    printf("\n=== AFTER FINAL GC (heap should be empty or only cyclic root if referenced) ===\n");
    print_heap();

    return 0;
}