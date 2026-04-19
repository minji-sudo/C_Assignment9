#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int* data;      
    int size;       
    int capacity;   
} ArrayList;

void init(ArrayList* list) {
    list->size = 0;
    list->capacity = 2; 
    list->data = (int*)malloc(list->capacity * sizeof(int));
    if (list->data == NULL) {
        printf("메모리 할당 실패\n");
        exit(1);
    }
}

int is_full(ArrayList* list) {
    return list->size == list->capacity;
}

void add(ArrayList* list, int item) {
    
    if (is_full(list)) {
        list->capacity *= 2;

        list->data = (int*)realloc(list->data, list->capacity * sizeof(int));

        if (list->data == NULL) {
            printf("메모리 재할당 실패\n");
            exit(1);
        }
        printf(">>  용량을 %d로 늘립니다\n", list->capacity);
    }

    list->data[list->size] = item;
    list->size++;
}

void print_list(ArrayList* list) {
    printf("현재 리스트: ");
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->data[i]);
    }
    printf("(size: %d / capacity: %d)\n", list->size, list->capacity);
}

void free_list(ArrayList* list) {
    free(list->data);
}
int main() {
    ArrayList list;
    init(&list);

    for (int i = 1; i <= 5; i++) {
        printf("\n데이터 %d 추가\n", i * 10);
        add(&list, i * 10);
        print_list(&list);
    }

    free_list(&list);

    return 0;
}
