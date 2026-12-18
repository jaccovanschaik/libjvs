#ifndef LIBJVS_LIST_H
#define LIBJVS_LIST_H

#include <stddef.h>
#include <stdbool.h>

/*
 * list.h: A package for handling linked lists of structs. To make a
 * struct "listable" it must have a "ListNode" struct named "_node" as
 * its first element.
 *
 * Notes:
 *
 * - Nodes should be zeroed (calloc, memset, "= { 0 }") before they are first
 *   inserted. The inserting functions overwrite the link fields, but
 *   they assert that the node isn't in a list yet, and that assertion is
 *   meaningless on uninitialized memory.
 * - Every node stores a pointer to the List it is in, so a List must not be
 *   copied or moved in memory (e.g. by realloc()) while it contains nodes.
 *
 * list.h is part of libjvs.
 *
 * Copyright: (c) 2004-2026 Jacco van Schaik (jacco@jaccovanschaik.net)
 *
 * This software is distributed under the terms of the MIT license. See
 * http://www.opensource.org/licenses/mit-license.php for details.
 */

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Forward declaration of the List and ListNode types.
 */
typedef struct ListNode ListNode;
typedef struct List List;

/*
 * A node in the list. Put a "ListNode" as the first element in a struct you
 * want to be "listable".
 */
struct ListNode {
  ListNode *next;
  ListNode *prev;
  List *list;
};

/*
 * The list itself. You may declare variables of type "List" yourself, but make
 * sure they are filled with null bytes before use. Something like
 *
 * List list = { 0 };
 *
 * Should do the trick. Also, make sure you clear the list before it goes out of
 * scope, or make sure you keep track of the elements in the list in some other
 * way, or you might end up with mamory leaks.
 */
struct List {
  ListNode *head;
  ListNode *tail;
  size_t length;
};

/*
 * Like &(p)->_node, but yields NULL if <p> is NULL, without dereferencing it.
 * Note that <p> is evaluated twice.
 */
#define LIST_NODE_OR_NULL(p) ((p) ? &(p)->_node : NULL)

#define listInsertHead(l, n) _listInsertHead((l), &(n)->_node)
#define listAppendTail(l, n) _listAppendTail((l), &(n)->_node)
#define listInsert(l, n, b)  _listInsert((l), &(n)->_node, LIST_NODE_OR_NULL(b))
#define listAppend(l, n, a)  _listAppend((l), &(n)->_node, LIST_NODE_OR_NULL(a))
#define listInsertOrdered(l, n, c)  _listInsertOrdered((l), &(n)->_node, (c))
#define listAppendOrdered(l, n, c)  _listAppendOrdered((l), &(n)->_node, (c))
#define listNext(n)          _listNext(&(n)->_node)
#define listPrev(n)          _listPrev(&(n)->_node)
#define listRemove(l, n)     _listRemove((l), &(n)->_node)
#define listContaining(n)    _listContaining(&(n)->_node)

/*
 * Create a new, empty list. Returns NULL if memory could not be allocated.
 */
List *listCreate(void);

/*
 * Initialize the list specified by <list>.
 */
void listInitialize(List *list);

/*
 * Insert <node> at the head of list <list>.
 */
void _listInsertHead(List *list, ListNode *node);

/*
 * Append <node> to the tail of list <list>.
 */
void _listAppendTail(List *list, ListNode *node);

/*
 * Insert <node> just before <before> in list <list>.
 */
void _listInsert(List *list, ListNode *node, ListNode *before);

/*
 * Append <node> to <after> in list <list>.
 */
void _listAppend(List *list, ListNode *node, ListNode *after);

/*
 * Insert <node> into <list>, maintaining the order in the list according to
 * comparison function <cmp>. If there are already one or more entries in the
 * list with the same "rank" as <node>, <node> will be inserted *before* those
 * entries. Also, this function starts searching from the head of the list, so
 * if you suspect <node> will end up near the head this might be the function
 * to use.
 */
void _listInsertOrdered(List *list, ListNode *node,
        int(*cmp)(const void *, const void *));

/*
 * Insert <node> into <list>, maintaining the order in the list according to
 * comparison function <cmp>. If there are already one or more entries in the
 * list with the same "rank" as <node>, <node> will be inserted *after* those
 * entries. Also, this function starts searching from the tail of the list, so
 * if you suspect <node> will end up near the tail this might be the function
 * to use.
 */
void _listAppendOrdered(List *list, ListNode *node,
        int(*cmp)(const void *, const void *));

/*
 * Remove <node> from list <list>.
 */
void _listRemove(List *list, ListNode *node);

/*
 * Return the node before <node>.
 */
void *_listPrev(const ListNode *node);

/*
 * Return the node following <node>.
 */
void *_listNext(const ListNode *node);

/*
 * Return the node at the head of <list>.
 */
void *listHead(const List *list);

/*
 * Return the node at the end of <list>.
 */
void *listTail(const List *list);

/*
 * Remove the first node in list <list> and return a pointer to it.
 */
void *listRemoveHead(List *list);

/*
 * Remove the last node in list <list> and return a pointer to it.
 */
void *listRemoveTail(List *list);

/*
 * Return the number of nodes in list <list>.
 */
int listLength(const List *list);

/*
 * Return non-zero (TRUE) if <list> is empty, zero (FALSE) otherwise.
 */
bool listIsEmpty(const List *list);

/*
 * Return the list that contains <node>, or NULL if <node> is not contained in
 * a list.
 */
List *_listContaining(const ListNode *node);

/*
 * Sort <list> using comparison function <cmp>, which should be a pointer to a
 * function that takes two pointers to list entries and that returns -1 or 1 if
 * <a> should be sorted before or after <b>, or 0 if their "rank" is the same.
 * The sort is stable, takes O(n log n) time and uses O(log n) stack space.
 * <cmp> must return normally (no longjmp).
 */
void listSort(List *list, int(*cmp)(const void *a, const void *b));

/*
 * Clear <list>, removing all items from it. They are not freed, though!
 */
void listClear(List *list);

/*
 * Clear <list>, then free it. All items are removed from the list, but not
 * freed!
 */
void listDestroy(List *list);

#ifdef __cplusplus
}
#endif

#endif
