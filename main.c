/*
 * main.c
 * Test cases for linked list
 */

#include "singly_linked_list.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

// simple test helpers
static int tests_run = 0;
static int tests_passed = 0;

static void check(const char *label, int condition) {
  tests_run++;
  if (condition) {
    tests_passed++;
    printf("  [PASS] %s\n", label);
  } else {
    printf("  [FAIL] %s\n", label);
  }
}

// Compare function for integers — follows the same convention as qsort:
//   returns negative if a < b, 0 if equal, positive if a > b
static int compare_ints(const void *a, const void *b) {
  return *(int *)a - *(int *)b;
}

// 1. list_create
static void test_list_create(void) {
  printf("\n--- test_list_create ---\n");
  LinkedList *list = list_create();
  check("list_create returns non-NULL", list != NULL);
  check("new list has size 0", list_size(list) == 0);
  list_destroy(list, NULL);
}

// 2. list_add
static void test_list_add(void) {
  printf("\n--- test_list_add ---\n");
  LinkedList *list = list_create();
  int a = 10, b = 20, c = 30;

  list_add(list, &a);
  list_add(list, &b);
  list_add(list, &c);
  check("size is 3 after three adds", list_size(list) == 3);

  void *out = NULL;
  list_get_at(list, 0, &out);
  check("index 0 == 10", *(int *)out == 10);

  list_get_at(list, 2, &out);
  check("index 2 == 30", *(int *)out == 30);

  check("list_add(NULL list) returns -1", list_add(NULL, &a) == -1);

  list_destroy(list, NULL);
}

// 3. list_insert_at
static void test_list_insert_at(void) {
  printf("\n--- test_list_insert_at ---\n");
  LinkedList *list = list_create();
  int a = 10, b = 20, c = 30, d = 99;

  list_add(list, &a);
  list_add(list, &b);
  list_add(list, &c);

  // Insert at head
  list_insert_at(list, 0, &d); // [99, 10, 20, 30]
  void *out = NULL;
  list_get_at(list, 0, &out);
  check("insert at head: new head == 99", *(int *)out == 99);
  check("size is 4 after insert", list_size(list) == 4);

  // Out-of-bounds insert
  check("insert out-of-bounds returns -1", list_insert_at(list, 9999, &d) == -1);
  list_destroy(list, NULL);
}

// 4. list_get_at
static void test_list_get_at(void) {
  printf("\n--- test_list_get_at ---\n");
  LinkedList *list = list_create();
  int a = 5, b = 15, c = 25;
  list_add(list, &a);
  list_add(list, &b);
  list_add(list, &c);

  void *out = NULL;
  list_get_at(list, 1, &out);
  check("get_at index 1 == 15", *(int *)out == 15);

  check("get_at out-of-bounds returns -1", list_get_at(list, 10, &out) == -1);
  check("get_at NULL list returns -1", list_get_at(NULL, 0, &out) == -1);
  list_destroy(list, NULL);
}

// 5. list_remove_at
static void test_list_remove_at(void) {
  printf("\n--- test_list_remove_at ---\n");
  LinkedList *list = list_create();
  int a = 1, b = 2, c = 3;
  list_add(list, &a);
  list_add(list, &b);
  list_add(list, &c);

  void *out = NULL;

  // Remove head
  list_remove_at(list, 0, &out);
  check("removed head value == 1", *(int *)out == 1);
  check("size is 2 after remove", list_size(list) == 2);

  // Remove from empty list
  LinkedList *empty = list_create();
  check("remove on empty list returns -1", list_remove_at(empty, 0, &out) == -1);
  list_destroy(empty, NULL);
  list_destroy(list, NULL);
}

// 6. list_size
static void test_list_size(void) {
  printf("\n--- test_list_size ---\n");
  check("list_size(NULL) == 0", list_size(NULL) == 0);
  LinkedList *list = list_create();
  int x = 42;
  list_add(list, &x);
  list_add(list, &x);
  check("size == 2 after two adds", list_size(list) == 2);

  void *out = NULL;
  list_remove_at(list, 0, &out);
  check("size == 1 after one remove", list_size(list) == 1);

  list_destroy(list, NULL);
}

// 7. list_destroy
static void test_list_destroy(void) {
  printf("\n--- test_list_destroy ---\n");

  LinkedList *list = list_create();
  int a = 1, b = 2;
  list_add(list, &a);
  list_add(list, &b);
  list_destroy(list, NULL);
  check("destroy populated list does not crash", 1);

  list_destroy(NULL, NULL);
  check("destroy NULL list does not crash", 1);
}

// 8. list_sort
static void test_list_sort(void) {
  printf("\n--- test_list_sort ---\n");

  void *out = NULL;

  // Sort a reverse-ordered list: [3, 2, 1] -> [1, 2, 3]
  LinkedList *list = list_create();
  int a = 3, b = 2, c = 1;
  list_add(list, &a);
  list_add(list, &b);
  list_add(list, &c);
  list_sort(list, compare_ints);
  list_get_at(list, 0, &out);
  check("reverse list: index 0 == 1", *(int *)out == 1);
  list_get_at(list, 1, &out);
  check("reverse list: index 1 == 2", *(int *)out == 2);
  list_get_at(list, 2, &out);
  check("reverse list: index 2 == 3", *(int *)out == 3);
  list_destroy(list, NULL);

  // Sort a random-order list: [5, 1, 4, 2, 3] -> [1, 2, 3, 4, 5]
  LinkedList *list2 = list_create();
  int v1 = 5, v2 = 1, v3 = 4, v4 = 2, v5 = 3;
  list_add(list2, &v1);
  list_add(list2, &v2);
  list_add(list2, &v3);
  list_add(list2, &v4);
  list_add(list2, &v5);
  list_sort(list2, compare_ints);
  int expected[] = {1, 2, 3, 4, 5};
  int all_match = 1;
  for (int i = 0; i < 5; i++) {
    list_get_at(list2, i, &out);
    if (*(int *)out != expected[i])
      all_match = 0;
  }
  check("random list: sorted correctly [1,2,3,4,5]", all_match);
  check("random list: size unchanged after sort", list_size(list2) == 5);
  list_destroy(list2, NULL);

  // Sort an already-sorted list: [1, 2, 3] -> [1, 2, 3]
  LinkedList *list3 = list_create();
  int x = 1, y = 2, z = 3;
  list_add(list3, &x);
  list_add(list3, &y);
  list_add(list3, &z);
  list_sort(list3, compare_ints);
  list_get_at(list3, 0, &out);
  check("already-sorted list: index 0 == 1", *(int *)out == 1);
  list_get_at(list3, 2, &out);
  check("already-sorted list: index 2 == 3", *(int *)out == 3);
  list_destroy(list3, NULL);

  // Sort a single-element list: [42] -> [42]
  LinkedList *list4 = list_create();
  int single = 42;
  list_add(list4, &single);
  list_sort(list4, compare_ints);
  list_get_at(list4, 0, &out);
  check("single element list: index 0 == 42", *(int *)out == 42);
  check("single element list: size still 1", list_size(list4) == 1);
  list_destroy(list4, NULL);

  // Sort a NULL list: should not crash
  list_sort(NULL, compare_ints);
  check("list_sort(NULL) does not crash", 1);

  // Verify tail pointer is correct after sort
  // Insert [30, 10, 20], sort -> [10, 20, 30], last element should be 30
  LinkedList *list5 = list_create();
  int p = 30, q = 10, r = 20;
  list_add(list5, &p);
  list_add(list5, &q);
  list_add(list5, &r);
  list_sort(list5, compare_ints);
  list_get_at(list5, list_size(list5) - 1, &out);
  check("tail pointer is correct after sort: last == 30", *(int *)out == 30);
  list_destroy(list5, NULL);
}

// 9. Iterator
static void test_iterator(void) {
  printf("\n--- test_iterator ---\n");
  LinkedList *list = list_create();
  int a = 10, b = 20, c = 30;
  list_add(list, &a);
  list_add(list, &b);
  list_add(list, &c);

  ListIterator *it = list_iterator_create(list);
  check("iterator create returns non-NULL", it != NULL);

  void *out = NULL;
  int idx = 0;
  int expected[] = {10, 20, 30};
  int all_match = 1;
  while (list_iterator_next(it, &out) == 1) {
    if (*(int *)out != expected[idx++])
      all_match = 0;
  }
  check("iterator visited all 3 elements in order", idx == 3 && all_match);

  // Reset and re-traverse
  list_iterator_reset(it);
  idx = 0;
  all_match = 1;
  while (list_iterator_next(it, &out) == 1) {
    if (*(int *)out != expected[idx++])
      all_match = 0;
  }
  check("iterator re-traverses correctly after reset", idx == 3 && all_match);

  list_iterator_destroy(it);

  check("iterator_create(NULL) returns NULL", list_iterator_create(NULL) == NULL);

  list_destroy(list, NULL);
}

// Main function to run all tests
int main(void) {
  printf("______________________________________\n");
  printf(" Singly Linked List Tests \n");
  printf("______________________________________\n");

  test_list_create();
  test_list_add();
  test_list_insert_at();
  test_list_get_at();
  test_list_remove_at();
  test_list_size();
  test_list_destroy();
  test_iterator();
  test_list_sort();

  printf("\n______________________________________\n");
  printf("  Results: %d / %d tests passed\n", tests_passed, tests_run);
  printf("______________________________________\n");

  return (tests_passed == tests_run) ? 0 : 1;
}