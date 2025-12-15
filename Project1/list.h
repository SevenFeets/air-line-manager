/********************************************/
/*   list.h                                 */
/*   a dynamic  linked list with a header   */
/********************************************/

#ifndef _LIST_
#define _LIST_

#include "def.h"


/*** Definitions ***/

// List
typedef struct
{
	NODE head;
}LIST;


/*** Function prototypes ***/

BOOL List_init(LIST* pList);					// create new list

NODE* List_insert(NODE* pNode, DATA Value);	// add new node after *pNode

BOOL List_delete(NODE* pNode, void freeFunction(void*));					// erase node after *pNode

const NODE* List_find(const NODE* pNode, DATA Value, int compare(const void*, const void*));		// return a pointer to the node 

BOOL List_free(LIST* pList, void (*freeFunction)(void*));					// free list memory

int List_print(const LIST* pList, void (*print)(const void*));					// print the list content

#endif
