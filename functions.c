// Barbu Costin-Adrian 311CB

#include "header.h"

int comp(satellite *a, satellite *b) {
    // Sortare dupa frecventa
    if (a->freq != b->freq)
        return a->freq < b->freq;

    // Sortare lexicografica
    return strcmp(a->name, b->name) < 0;
}

// Alocare memorie satelit
satellite* allocSatellite(int freq, char *name) {
    satellite *s = (satellite*)malloc(sizeof(satellite));
    if (s == NULL)
        return NULL;

    s->freq = freq;
    s->name = (char*)malloc(strlen(name) + 1);
    strcpy(s->name, name);
    s->left = NULL;
    s->right = NULL;

    return s;
}

// Eliberare memorie satelit
void freeSatellite(satellite *s) {
    free(s->name);
    free(s);
    s = NULL;
}

// Alocare memorie heap
heap* allocHeap(int maxSize, cmp comp) {
    heap *h = (heap*)malloc(sizeof(heap));
    if (h == NULL)
        return NULL;

    h->v = (satellite**)malloc(maxSize * sizeof(satellite*));
    if (h->v == NULL) {
        free(h);
        return NULL;
    }

    h->maxSize = maxSize;
    h->satNum = 0;
    h->comp = comp;

    return h;
}

// Eliberare memorie heap
void freeHeap(heap *h) {
    free(h->v);
    free(h);
}

// Inserare in heap
void insertHeap(heap *h, satellite *s) {
    // Depasire dimensiune heap
    if (h->satNum == h->maxSize) {
        // Realocare
        satellite **temp = (satellite**)realloc(h->v, (h->maxSize + 1) * sizeof(satellite*));
        if (temp == NULL)
            return;

        h->maxSize++;
        h->v = temp;
    }

    int start = h->satNum;
    int parent = (start - 1) / 2;
    h->v[start] = s;
    h->satNum++;

    // Inserare propriuzisa
    while (start > 0 && h->comp(h->v[parent], h->v[start]) == 0) {
        satellite *temp = h->v[start];
        h->v[start] = h->v[parent];
        h->v[parent] = temp;

        start = parent;
        parent = (start - 1) / 2;
    }
}

// Extragere din heap
satellite* extractHeap(heap *h) {
    if (h->satNum == 0)
        return NULL;

    satellite *s = h->v[0];
    h->satNum--;
    h->v[0] = h->v[h->satNum];

    int start = 0, left = 1, right = 2;
    while (left < h->satNum) {
        int pos = left;

        if (right < h->satNum && h->comp(h->v[left], h->v[right]) == 0)
            pos = right;
        if (h->comp(h->v[start], h->v[pos]) == 1)
            break;
        else {
            satellite *temp = h->v[pos];
            h->v[pos] = h->v[start];
            h->v[start] = temp;

            start = pos;
            left = 2 * start + 1;
            right = 2 * start + 2;
        }
    }

    return s;
}

// Alocare memorie coada
queue* allocQueue() {
    queue *q = (queue*)malloc(sizeof(queue));
    if (q == NULL)
        return NULL;

    q->front = q->rear = NULL;
    return q;
}

// Inserare in coada
void insertQueue(queue *q, satellite *s) {
    queueCell *cell = (queueCell*)malloc(sizeof(queueCell));
    if (cell == NULL)
        return;

    cell->info = s;
    cell->next = NULL;

    if (q->rear == NULL) {
        q->front = q->rear = cell;
        return;
    }

    q->rear->next = cell;
    q->rear = cell;
}

// Extragere din coada
satellite* extractQueue(queue *q) {
    if (q->front == NULL)
        return NULL;

    queueCell *temp = q->front;
    satellite *s = temp->info;
    q->front = q->front->next;

    if (q->front == NULL)
        q->rear = NULL;

    free(temp);

    return s;
}

// Citire sateliti si inserare in heap
heap* readSatellite(FILE *input) {
    int satNum;
    fscanf(input, "%d", &satNum);

    char name[MAX_NAME_LEN];

    heap *h = allocHeap(satNum, comp);
    for (int i = 0; i < satNum; i++) {
        int freq;
        fscanf(input, "%d %s", &freq, name);
        satellite *s = allocSatellite(freq, name);
        insertHeap(h, s);  // Inserare in heap
    }

    return h;
}

// Construire arbore binar
satellite* createBinaryTree(heap *h) {
    satellite *root = NULL;

    // Se opreste cand nu mai exista sateliti in heap
    while (h->satNum != 0) {
        satellite *sLeft, *sRight, *sNew;
        sLeft = extractHeap(h);
        sRight = extractHeap(h);

        // Construire satelit nou
        int newFreq = sLeft->freq + sRight->freq;
        char newName[MAX_NAME_LEN];
        strcpy(newName, sLeft->name);
        strcat(newName, sRight->name);
        sNew = allocSatellite(newFreq, newName);

        // Creare de legaturi
        sNew->left = sLeft;
        sNew->right = sRight;

        // Daca mai exista alti sateliti, se adauga si noul satelit in heap
        if (h->satNum != 0)
            insertHeap(h, sNew);

        // Noul satelit devine radacina
        root = sNew;
    }

    // Eliberare heap
    freeHeap(h);

    return root;
}

// Eliberare memorie arbore binar
void freeTree(satellite *root) {
    if (root == NULL)
        return;

    freeTree(root->left);
    freeTree(root->right);
    freeSatellite(root);
}

// Afisare arbore binar
void printTree(FILE *output, satellite *root) {
    if (root == NULL)
        return;

    // Creare coada si inserare radacina
    queue *q = allocQueue();
    insertQueue(q, root);

    // Cat timp coada nu este vida
    while (q->front != NULL) {
        int levelSize = 0;
        queueCell *temp = q->front;
        while (temp) {  // Se calculeaza numarul de sateliti de pe nivelul curent
            levelSize++;
            temp = temp->next;
        }

        // Se afiseaza satelitii de pe nivelul curent
        for (int i = 0; i < levelSize; i++) {
            satellite *current = extractQueue(q);
            fprintf(output, "%d-%s ", current->freq, current->name);

            // Se adauga fii in coada, daca exista
            if (current->left != NULL) {
                insertQueue(q, current->left);
                insertQueue(q, current->right);
            }
        }

        fprintf(output, "\n");
    }

    // Eliberare memorie coada
    free(q);
}

void decodeMessage(FILE *input, FILE *output, satellite *root) {
    int msgNum;
    fscanf(input, "%d", &msgNum);

    char message[MAX_CODE_LEN];

    for (int i = 0; i < msgNum; i++) {
        fscanf(input, "%s", message);

        // Se parcurge sirul, caracter cu caracter
        for (int j = 0; message[j] != '\0'; j++) {
            satellite *it = root;

            // Cat timp nodul nu e frunza si sirul nu s-a terminat
            while (it->left != NULL && message[j] != '\0') {
                if (message[j] == '0')
                    it = it->left;
                else if (message[j] == '1')
                    it = it->right;
                j++;
            }

            j--;

            // Daca satelitul este frunza, se afiseaza
            if (it->left == NULL)
                fprintf(output, "%s ", it->name);
        }

        fprintf(output, "\n");
    }
}

int searchTree(satellite *root, char *name, char *path, int depth) {
    if (root == NULL)
        return 0;

    // Satelitul cautat este gasit, se marcheaza cu NULL finalul vectorului
    if (strcmp(root->name, name) == 0) {
        path[depth] = '\0';
        return 1;
    }

    // Cautare la stanga
    path[depth] = '0';
    if (searchTree(root->left, name, path, depth + 1))
        return 1;

    // Cautare la dreapta
    path[depth] = '1';
    if (searchTree(root->right, name, path, depth + 1))
        return 1;

    // Nu a fost gasit, se marcheaza cu NULL
    path[depth] = '\0';

    return 0;
}

void encodeMessage(FILE *input, FILE *output, satellite *root) {
    int satNum;
    fscanf(input, "%d", &satNum);

    char name[MAX_NAME_LEN];

    for (int i = 0; i < satNum; i++) {
        fscanf(input, "%s", name);

        // Se retine drumul intr-un vector auxiliar
        char path[MAX_CODE_LEN];
        searchTree(root, name, path, 0);

        // Se afiseaza drumul
        fprintf(output, "%s", path);
    }

    fprintf(output, "\n");
}

// Cautare satelit in vector de cuvinte
int findSatellite(char *name, char names[][MAX_NAME_LEN], int satNum) {
    for (int i = 0; i < satNum; i++)
        if (strcmp(name, names[i]) == 0)
            return 1;
    return 0;
}

int findCommonAncestor(satellite *root, char names[][MAX_NAME_LEN], int satNum, satellite **comAncestor) {
    if (root == NULL)
        return 0;

    // Cautare in fiul stang si cel drept
    int cntLeft = findCommonAncestor(root->left, names, satNum, comAncestor);
    int cntRight = findCommonAncestor(root->right, names, satNum, comAncestor);

    // Cautare satelit curent in vectorul de cuvinte
    int satFound = findSatellite(root->name, names, satNum);

    // Totalul satelitilor din vectorul de cuvinte
    int total = cntLeft + cntRight + satFound;

    // Daca s-au gasit toti satelitii, satelitul curent este parintele comun
    if (total == satNum && *comAncestor == NULL)
        *comAncestor = root;

    return total;
}

void repairSatellite(FILE *input, FILE *output, satellite *root) {
    int satNum;
    fscanf(input, "%d", &satNum);

    char names[satNum][MAX_NAME_LEN];

    // Se retin numele satelitilor intr-un vector de cuvinte
    for (int i = 0; i < satNum; i++)
        fscanf(input, "%s", names[i]);

    satellite *comAncestor = NULL;
    findCommonAncestor(root, names, satNum, &comAncestor);

    fprintf(output, "%s\n", comAncestor->name);
}
