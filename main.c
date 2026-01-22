// Barbu Costin-Adrian 311CB

#include "header.h"

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "%s\n", ERR_MSG);
        return 1;
    }

    int task = atoi(argv[1] + 2);
    FILE *input = fopen(argv[2], "r");
    FILE *output;
    if (strcmp(argv[3], "stdout") == 0)
        output = stdout;
    else
        output = fopen(argv[3], "w");

    // Citire sateliti si inserare in heap
    heap *h = readSatellite(input);

    // Creare arbore binar
    satellite *root = createBinaryTree(h);

    switch (task) {
        case 1:
            printTree(output, root);
            break;
        case 2:
            decodeMessage(input, output, root);
            break;
        case 3:
            encodeMessage(input, output, root);
            break;
        case 4:
            repairSatellite(input, output, root);
            break;
    }

    // Eliberare memorie arbore binar
    freeTree(root);

    return 0;
}
