// from lb1 nu2api/nucore/nulist_unk.cpp

#include "nulist.h"
#include <stddef.h>
extern "C" {

    //@KEEP
    void NuListAppend(NULISTHDR *list, NULISTLNK *node) {
        node->next = NULL;
        node->prev = list->tail;
        if (list->tail != NULL) {
            list->tail->next = node;
        }
        list->tail = node;
        if (list->head == NULL) {
            list->head = node;
        }
    }

    void NuListInsert(NULISTHDR *list, NULISTLNK *node);

    //@KEEP
    void NuListInsertBefore(NULISTHDR *list, NULISTLNK *position, NULISTLNK *node) {
        if (position != NULL) {
            node->next = position;
            node->prev = position->prev;
            if (position->prev != NULL) {
                position->prev->next = node;
            } else {
                list->head = node;
            }
            position->prev = node;
        } else {
            NuListInsert(list, node);
        }
    }

    //@KEEP
    void NuListInsertAfter(NULISTHDR *list, NULISTLNK *position, NULISTLNK *node) {
        if (position != NULL) {
            node->prev = position;
            node->next = position->next;
            if (position->next != NULL) {
                position->next->prev = node;
            } else {
                list->tail = node;
            }
            position->next = node;
        } else {
            NuListAppend(list, node);
        }
    }

    //@KEEP
}

NULISTLNK *NuListGetHead(NULISTHDR *list) {
    return list->head;
}

NULISTLNK *NuListGetTail(NULISTHDR *list) {
    return list->tail;
}

NULISTLNK *NuListGetNext(NULISTHDR *list, NULISTLNK *node) {
    if (node) {
        return node->next;
    }
    return list->head;
}

extern "C" {

    //@KEEP
    int NuListCheck(NULISTHDR *list) {
        int count = 0;
        for (NULISTLNK *node = list->head; node != NULL; node = node->next) {
            count++;
        }
        return count;
    }

    //@KEEP
    void NuListInsert(NULISTHDR *list, NULISTLNK *node) {
        node->next = list->head;
        node->prev = NULL;
        if (list->head != NULL) {
            list->head->prev = node;
        }
        if (list->tail == NULL) {
            list->tail = node;
        }
        list->head = node;
    }
}

// from saga-pc nu2api/nucore_includes.c
#include <windows.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include <objbase.h>
#include <oleauto.h>
#include <math.h>
#include <xmmintrin.h>
#include <string.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
void NuListAppend(NULISTHDR *list, NULISTLNK *node);
#pragma pack(push, 4)
#pragma pack(pop)
