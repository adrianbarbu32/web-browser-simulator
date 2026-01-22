// Barbu Costin-Adrian 311CB

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ERR_MSG "Usage: ./tema2 [-c1 | -c2 | -c3 | -c4 | -c5] [input_file] [output_file]"
#define MAX_NAME_LEN 1500
#define MAX_CODE_LEN 1000

typedef struct satellite satellite;
typedef struct heap heap;
typedef struct queueCell queueCell;
typedef struct queue queue;
typedef int (*cmp)(satellite*, satellite*);

int comp(satellite*, satellite*);
satellite* allocSatellite(int, char*);
void freeSatellite(satellite*);
heap* allocHeap(int, cmp);
void freeHeap(heap*);
void insertHeap(heap*, satellite*);
satellite* extractHeap(heap*);
queue* allocQueue();
void insertQueue(queue*, satellite*);
satellite* extractQueue(queue*);
heap* readSatellite(FILE*);
satellite* createBinaryTree(heap*);
void freeTree(satellite*);
void printTree(FILE*, satellite*);
void decodeMessage(FILE*, FILE*, satellite*);
int searchTree( satellite*, char*, char*, int);
void encodeMessage(FILE*, FILE*, satellite*);
int findSatellite(char*, char[][MAX_NAME_LEN], int);
int findCommonAncestor(satellite*, char[][MAX_NAME_LEN], int, satellite**);
void repairSatellite(FILE*, FILE*, satellite*);

typedef struct satellite {
    char *name;
    int freq;
    satellite *left, *right;
} satellite;

typedef struct heap {
    int satNum, maxSize;
    satellite **v;
    cmp comp;
} heap;

typedef struct queueCell {
    satellite *info;
    queueCell *next;
} queueCell;

typedef struct queue {
    queueCell *front, *rear;
} queue;
