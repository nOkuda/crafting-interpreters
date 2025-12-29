#include <stdio.h>
#include <stdlib.h>

struct ListNode {
    int value;
    struct ListNode* prev;
    struct ListNode* next;
} ListNode;

struct LinkedList {
    struct ListNode* head;
    struct ListNode* tail;
};

int destroy_linked_list(struct LinkedList* list) {
    return 0;
}

void print_node(struct ListNode* cur) {
    if (cur != NULL) {
        printf("(%p;value=%d,prev=%p,next=%p)", cur, cur->value, cur->prev, cur->next);
    } else {
        printf("(%p)", cur);
    }
}

void print_list(struct LinkedList* list) {
    struct ListNode* head = list->head;
    printf("[");
    if (head != NULL) {
        struct ListNode* cur = head;
        while (1) {
            print_node(cur);
            cur = cur->next;
            if (cur == NULL) {
                break;
            }
            printf(", ");
        }
    }
    printf("]\n");
}

struct ListNode* insert(struct LinkedList* list, int value) {
    struct ListNode* cur = malloc(sizeof(struct ListNode));
    cur->value = value;
    if (list->tail != NULL) {
        cur->prev = list->tail;
        list->tail->next = cur;
        list->tail = cur;
    } else {
        // list is empty
        cur->prev = NULL;
        list->head = cur;
        list->tail = cur;
    }
    cur->next = NULL;
    return cur;
}

struct ListNode* find(struct LinkedList* list, int value) {
    struct ListNode* cur = list->head;
    while (cur != NULL && cur->value != value) {
        cur = cur->next;
    }
    return cur;
}

int delete(struct LinkedList* list, int value) {
    struct ListNode* found = find(list, value);
    if (found == NULL) {
        // value for deletion not found
        return -1;
    }
    if (list->head == found) {
        // first item is for deletion
        list->head = found->next;
        if (found->next == NULL) {
            // only item in list is for deletion
            list->tail = NULL;
        }
    } else if (list->tail == found) {
        // last item is for deletion
        list->tail = found->prev;
        found->prev->next = NULL;
        // we already know that there is more than one item in the list because
        // of earlier check
    } else {
        // middle item is for deletion
        found->prev->next = found->next;
        found->next->prev = found->prev;
    }
    int result = found->value;
    free(found);
    return result;
}

int main() {
    printf("# Creating linked list\n");
    struct LinkedList list = {0};
    print_list(&list);
    printf("# Inserting value '1'\n");
    insert(&list, 1);
    print_list(&list);
    printf("# Inserting value '2'\n");
    insert(&list, 2);
    print_list(&list);
    printf("# Inserting value '3'\n");
    insert(&list, 3);
    print_list(&list);
    printf("# Inserting value '4'\n");
    insert(&list, 4);
    print_list(&list);
    printf("# Finding value '2'\n");
    struct ListNode* found = find(&list, 2);
    print_node(found);
    printf("\n");
    printf("# Finding value '5'\n");
    found = find(&list, 5);
    print_node(found);
    printf("\n");
    printf("# Deleting value 2\n");
    delete(&list, 2);
    print_list(&list);
    printf("# Deleting value 4\n");
    delete(&list, 4);
    print_list(&list);
    printf("# Deleting value 1\n");
    delete(&list, 1);
    print_list(&list);
    printf("# Deleting value 3\n");
    delete(&list, 3);
    print_list(&list);
    return 0;
}
