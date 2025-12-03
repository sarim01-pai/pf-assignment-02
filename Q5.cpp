#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <error.h>

#define INITIAL_CAPACITY 5
#define MAX_INPUT 1000      // safe input size

// ------------------------
//     Editor Structure
// ------------------------
typedef struct {
    char **lines;      // dynamic array of char* pointers
    int size;          // how many lines currently stored
    int capacity;      // allocated pointer capacity
} Editor;

// ------------------------
//     Function Prototypes
// ------------------------
Editor* createEditor();
void insertLine(Editor *ed, int index, const char *text);
void deleteLine(Editor *ed, int index);
void printAllLines(Editor *ed);
void shrinkToFit(Editor *ed);
void saveToFile(Editor *ed, const char *filename);
void loadFromFile(Editor *ed, const char *filename);
void freeAll(Editor *ed);

// ------------------------
//       Create Editor
// ------------------------
Editor* createEditor() {
    Editor *ed = (Editor*)malloc(sizeof(Editor));
    if (!ed) {
        error(1, 0, "Failed to allocate editor structure.");
    }

    ed->capacity = INITIAL_CAPACITY;
    ed->size = 0;

    // Allocate pointer array correctly
    ed->lines = (char**)malloc(ed->capacity * sizeof(char*));
    if (!ed->lines) {
        error(1, 0, "Failed to allocate line pointer array.");
    }

    return ed;
}

// ------------------------
//   Insert Line Function
// ------------------------
void insertLine(Editor *ed, int index, const char *text) {
    if (index < 0 || index > ed->size) {
        printf("Invalid index.\n");
        return;
    }

    // Grow if needed
    if (ed->size == ed->capacity) {
        ed->capacity *= 2;
        char **temp = realloc(ed->lines, ed->capacity * sizeof(char*));
        if (!temp) {
            error(1, 0, "Failed to grow memory.");
        }
        ed->lines = temp;
    }

    // Shift pointers (NOT strings)
    memmove(&ed->lines[index + 1], &ed->lines[index],
            (ed->size - index) * sizeof(char*));

    // Allocate exact memory for the new line
    ed->lines[index] = malloc(strlen(text) + 1);
    if (!ed->lines[index]) {
        error(1, 0, "Failed to allocate memory for new line.");
    }

    strcpy(ed->lines[index], text);
    ed->size++;
}

// ------------------------
//    Delete Line Function
// ------------------------
void deleteLine(Editor *ed, int index) {
    if (index < 0 || index >= ed->size) {
        printf("Invalid index.\n");
        return;
    }

    free(ed->lines[index]);

    memmove(&ed->lines[index], &ed->lines[index + 1],
            (ed->size - index - 1) * sizeof(char*));

    ed->size--;
}

// ------------------------
//    Print All Lines
// ------------------------
void printAllLines(Editor *ed) {
    printf("\n----- TEXT BUFFER -----\n");
    for (int i = 0; i < ed->size; i++) {
        printf("%d: %s", i, ed->lines[i]);
    }
    printf("------------------------\n");
}

// ------------------------
//       Shrink to Fit
// ------------------------
void shrinkToFit(Editor *ed) {
    char **temp = realloc(ed->lines, ed->size * sizeof(char*));
    if (!temp) {
        error(1, 0, "Failed to shrink memory.");
    }
    ed->capacity = ed->size;
    ed->lines = temp;
}

// ------------------------
//       Save to File
// ------------------------
void saveToFile(Editor *ed, const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        error(1, 0, "Could not open file for saving.");
    }

    for (int i = 0; i < ed->size; i++) {
        fprintf(fp, "%s", ed->lines[i]);
    }

    fclose(fp);
}

// ------------------------
//        Load File
// ------------------------
void loadFromFile(Editor *ed, const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        error(1, 0, "Could not open file to load.");
    }

    char buffer[MAX_INPUT];

    while (fgets(buffer, MAX_INPUT, fp)) {
        insertLine(ed, ed->size, buffer);
    }

    fclose(fp);
}

// ------------------------
//      Free All Memory
// ------------------------
void freeAll(Editor *ed) {
    for (int i = 0; i < ed->size; i++) {
        free(ed->lines[i]);
    }
    free(ed->lines);
    free(ed);
}

// ------------------------
//         MAIN
// ------------------------
int main() {
    Editor *ed = createEditor();

    insertLine(ed, 0, "This is line one.\n");
    insertLine(ed, 1, "This is line two.\n");
    insertLine(ed, 1, "Inserted between 1 and 2.\n");

    printAllLines(ed);

    deleteLine(ed, 1);
    printAllLines(ed);

    shrinkToFit(ed);

    saveToFile(ed, "output.txt");

    freeAll(ed);
    return 0;
}

