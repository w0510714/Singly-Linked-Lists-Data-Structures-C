#include "singly_linked_list.h"
#include <stdlib.h>

// define the structure of the linked list node
typedef struct mainNode {
  void *data;
  struct mainNode *next;
} mainNode;

// define the structure of the linked list
struct LinkedList {
  mainNode *head;
  mainNode *tail;
  size_t size;
};

LinkedList *list_create(void) {
  LinkedList *list = (LinkedList *)malloc(sizeof(LinkedList));
  if (list == NULL) {
    return NULL; // list is null because failed to allocate memory
  }

  // initialize the linked list
  list->head = NULL;
  list->tail = NULL;
  list->size = 0;
  return list;
}

int list_add(LinkedList *list, void *data) {
  if (list == NULL || data == NULL) {
    return -1; // list or data is null, cannot add item
  }

  mainNode *newNode = (mainNode *)malloc(sizeof(mainNode));
  if (newNode == NULL) {
    return -1; // did not successfully allocate memory for newNode
  }

  // initialize the new node
  newNode->data = data;
  newNode->next = NULL;

  // if the linked list is empty, set head and tail to the new node
  if (list->head == NULL) {
    list->head = newNode;
    list->tail = newNode;
  } else {
    list->tail->next = newNode; // we need to set the next pointer of the
                                // current tail to the new node
    list->tail = newNode;       // update the tail to the new node
  }

  list->size++; // increment list size
  return 0;     // successfully added newItem to the linked list
}

int list_insert_at(LinkedList *list, size_t index, void *data) {
  if (list == NULL || data == NULL) {
    return -1; // list or data is null, cannot insert item
  }

  if (index > list->size) {
    return -1; // index is out of bounds
  }

  mainNode *newNode = (mainNode *)malloc(sizeof(mainNode));
  if (newNode == NULL) {
    return -1; // did not successfully allocate memory for newNode
  }

  // initialize the new node
  newNode->data = data;
  newNode->next = NULL;

  if (index == 0) { // inserting at the head of the list
    newNode->next = list->head;
    list->head = newNode;
    if (list->size == 0) {
      list->tail = newNode; // if the list was empty, update tail as well
    }
  } else { // inserting at index greater than 0
    mainNode *current = list->head;
    for (size_t i = 0; i < index - 1; i++) {
      current = current->next; // traveling the linked list to the node before
                               // the desired index
    }
    newNode->next = current->next; // set the next pointer of the new node to
                                   // the current node's next
    current->next =
        newNode; // set the next pointer of the current node to the new node

    if (newNode->next == NULL) {
      list->tail = newNode; // if we inserted at the end, update tail
    }
  }

  list->size++; // increment list size
  return 0;     // successfully inserted item at the desired index
}

int list_get_at(LinkedList *list, size_t index, void **out_data) {
  if (list == NULL || out_data == NULL) {
    return -1; // list or out_data is null, cannot retrieve value
  }

  if (index >= list->size) {
    return -1; // index is out of bounds
  }

  // Retrieving the value at the specified index by traveling through the linked
  // list
  mainNode *current = list->head;
  for (size_t i = 0; i < index; i++) {
    current = current->next; // traveling the linked list to the desired index
  }

  *out_data = current->data; // set the output data pointer to the stored data
  return 0; // successfully retrieved the value at the desired index
}

int list_remove_at(LinkedList *list, size_t index, void **out_data) {
  if (list == NULL || out_data == NULL) {
    return -1; // list or out_data is null, cannot remove item
  }

  if (index >= list->size) {
    return -1; // index is out of bounds
  }

  mainNode *current = list->head;
  mainNode *previous = NULL;

  for (size_t i = 0; i < index; i++) {
    previous = current;
    current = current->next; // traveling the linked list to the desired index
  }

  // Remove the node at the specified index
  if (previous == NULL) {
    list->head = current->next; // removing the head node
  } else {
    previous->next = current->next; // bypassing the current node
  }

  if (current == list->tail) {
    list->tail = previous; // update tail if we removed the last node
  }

  *out_data = current->data; // store the original data pointer
  free(current);             // free the memory allocated for the removed node
  list->size--;              // decrement list size
  return 0; // successfully removed the item at the desired index
}

size_t list_size(const LinkedList *list) {
  if (list == NULL) {
    return 0; // list is null, size is considered to be 0
  }
  return list->size;
}

void list_destroy(LinkedList *list, void (*free_func)(void *)) {
  if (list == NULL) {
    return; // nothing to destroy
  }

  // free all nodes in the linked list
  mainNode *current = list->head;
  while (current != NULL) {
    mainNode *temp = current;
    current = current->next;
    if (free_func != NULL) {
      free_func(temp->data);
    }
    free(temp);
  }
  // free the rest of the linked list
  free(list);
}

// define the structure of the list iterator
struct ListIterator {
  LinkedList *list;
  mainNode *current;
};

ListIterator *list_iterator_create(LinkedList *list) {
  if (list == NULL) {
    return NULL; // cannot create an iterator for a null list
  }

  ListIterator *iter = (ListIterator *)malloc(sizeof(ListIterator));
  if (iter == NULL) {
    return NULL; // failed to allocate memory for the iterator
  }

  iter->list = list;
  iter->current = list->head; // start at the head of the list
  return iter;
}

int list_iterator_next(ListIterator *iter, void **out_data) {
  if (iter == NULL || out_data == NULL) {
    return -1; // iterator or output data pointer is null (bad argument)
  }

  if (iter->current == NULL) {
    return 0; // end of the list has been reached
  }

  *out_data =
      iter->current->data; // set the output data pointer to the stored data
  iter->current = iter->current->next; // advance the iterator to the next node
  return 1;                            // successfully retrieved the next item
}

void list_iterator_reset(ListIterator *iter) {
  if (iter == NULL) {
    return; // cannot reset a null iterator
  }
  iter->current =
      iter->list->head; // reset the iterator to the head of the list
}

void list_iterator_destroy(ListIterator *iter) {
  if (iter == NULL) {
    return; // nothing to destroy
  }
  free(iter); // free the memory allocated for the iterator
}

static void merge_split(mainNode *head, mainNode **left, mainNode **right) {
  if (head == NULL || head->next == NULL) { // base case for recursion
    *left = head;
    *right = NULL;
    return;
  }

  mainNode *single_step = head;
  mainNode *double_step = head->next;

  while (double_step != NULL && double_step->next != NULL) { // split the list into two halves
    single_step = single_step->next;
    double_step = double_step->next->next;
  }

  *left = head; // set the left half to the head of the list
  *right = single_step->next; // set the right half to the node after the midpoint
  single_step->next = NULL; // set the next of the midpoint to NULL to split the list
}

static mainNode *merge_sorted(mainNode *left, mainNode *right, int (*compare)(const void *, const void *)) {
  if (left == NULL) {
    return right;
  }
  if (right == NULL) {
    return left;
  }

  mainNode *result = NULL;
  if (compare(left->data, right->data) <= 0) { // compare the front of each chain using 'compare', picks the smaller node, and recurses on the remainder
    result = left;
    result->next = merge_sorted(left->next, right, compare);
  } else { // if the right node is smaller, set the result to the right node and recurse on the remainder
    result = right;
    result->next = merge_sorted(left, right->next, compare);
  }
  return result;
}

static mainNode *merge_sort_nodes(mainNode *head, int (*compare)(const void *, const void *)) {
  if (head == NULL || head->next == NULL) { // base case for recursion
    return head;
  }

  mainNode *left = NULL;
  mainNode *right = NULL;
  merge_split(head, &left, &right); // split the list into two halves

  left = merge_sort_nodes(left, compare); // recursively sort the left half
  right = merge_sort_nodes(right, compare); // recursively sort the right half

  return merge_sorted(left, right, compare); // merge the two sorted halves
}

void list_sort(LinkedList *list, int (*compare)(const void *a, const void *b)) {
  if (list == NULL || list == 0 || list->head == NULL || list->tail == NULL) { // base case for recursion
    return;
  }

  list->head = merge_sort_nodes(list->head, compare); // sort the list

  mainNode *current = list->head;
  while (current->next != NULL) { // find the tail of the sorted list
    current = current->next;
  }

  list->tail = current; // set the tail of the list
}
