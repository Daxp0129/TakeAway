#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

// Node structure for sparse matrix
typedef struct node {
    int32_t row, column;
    double value;
    struct node* rowPtr;
    struct node* colPtr;
} node;

// Matrix structure
typedef struct matrix {
    node** rowList;
    node** columnList;
    int32_t rows, columns;
} matrix;

// Function to create a new node
node* createNode(int32_t r, int32_t c, double value) {
    node* newNode = (node*)malloc(sizeof(node));
    newNode->row = r;
    newNode->column = c;
    newNode->value = value;
    newNode->rowPtr = NULL;
    newNode->colPtr = NULL;
    return newNode;
}

// Function to create a matrix
matrix* createMatrix(int32_t rows, int32_t columns) {
    matrix* mat = (matrix*)malloc(sizeof(matrix));
    mat->rows = rows;
    mat->columns = columns;
    mat->rowList = (node**)calloc(rows, sizeof(node*));
    mat->columnList = (node**)calloc(columns, sizeof(node*));
    return mat;
}

// Function to insert an element into the matrix
void insertElement(matrix* mat, int32_t row, int32_t column, double value) {
    if (value == 0) return;
    node* newNode = createNode(row, column, value);

    // Insert into row
    node* prev = NULL;
    node* current = mat->rowList[row];
    while (current && current->column < column) {
        prev = current;
        current = current->rowPtr;
    }
    if (prev) prev->rowPtr = newNode;
    else mat->rowList[row] = newNode;
    newNode->rowPtr = current;

    // Insert into column
    prev = NULL;
    current = mat->columnList[column];
    while (current && current->row < row) {
        prev = current;
        current = current->colPtr;
    }
    if (prev) prev->colPtr = newNode;
    else mat->columnList[column] = newNode;
    newNode->colPtr = current;
}

// Function to print the matrix
void printMatrix(matrix* mat) {
    for (int32_t i = 0; i < mat->rows; i++) {
        node* current = mat->rowList[i];
        for (int32_t j = 0; j < mat->columns; j++) {
            if (current && current->column == j) {
                printf("%.2f ", current->value);
                current = current->rowPtr;
            } else {
                printf("0.00 ");
            }
        }
        printf("\n");
    }
}

// Function to free the matrix
void freeMatrix(matrix* mat) {
    for (int32_t i = 0; i < mat->rows; i++) {
        node* current = mat->rowList[i];
        while (current) {
            node* temp = current;
            current = current->rowPtr;
            free(temp);
        }
    }
    free(mat->rowList);
    free(mat->columnList);
    free(mat);
}

// Function to resize the matrix (doubles the size)
void resize(matrix** m) {
    matrix* newm = createMatrix((*m)->rows * 2, (*m)->columns * 2);
    for (int32_t i = 0; i < (*m)->rows; i++) {
        node* current = (*m)->rowList[i];
        while (current) {
            insertElement(newm, current->row, current->column, current->value);
            current = current->rowPtr;
        }
    }
    freeMatrix(*m);
    *m = newm;
}

// Function to check for duplicate values
int32_t duplicate(matrix* mat, double check) {
    int32_t found = 0;
    for (int32_t i = 0; i < mat->rows; i++) {
        node* current = mat->rowList[i];
        while (current) {
            if (current->value == check) {
                printf("Found %.2f at row %d, column %d\n", check, current->row, current->column);
                found = 1;
            }
            current = current->rowPtr;
        }
    }
    if (!found)
        printf("Value %.2f not found in the matrix.\n", check);
    return found;
}

// Function to transpose the matrix
void transpose(matrix** m) {
    matrix* newm = createMatrix((*m)->columns, (*m)->rows);
    for (int32_t i = 0; i < (*m)->rows; i++) {
        node* current = (*m)->rowList[i];
        while (current) {
            insertElement(newm, current->column, current->row, current->value);
            current = current->rowPtr;
        }
    }
    freeMatrix(*m);
    *m = newm;
}

// Function to insert a row and column at the beginning
void insertAtBeginning(matrix** m, double v) {
    matrix* newm = createMatrix((*m)->rows + 1, (*m)->columns + 1);
    insertElement(newm, 0, 0, v);
    for (int32_t i = 0; i < (*m)->rows; i++) {
        node* current = (*m)->rowList[i];
        while (current) {
            insertElement(newm, current->row + 1, current->column + 1, current->value);
            current = current->rowPtr;
        }
    }
    freeMatrix(*m);
    *m = newm;
}

// Main function with user input
int32_t main() {
    int32_t rows, columns, n, r, c;
    double val;

    printf("Enter number of rows and columns: ");
    scanf("%d %d", &rows, &columns);

    matrix* mat = createMatrix(rows, columns);

    printf("Enter number of non-zero elements to insert: ");
    scanf("%d", &n);

    for (int i = 0; i < n; ++i) {
        printf("Element %d - Enter row, column, value: ", i + 1);
        scanf("%d %d %lf", &r, &c, &val);
        if (r >= 0 && r < rows && c >= 0 && c < columns) {
            insertElement(mat, r, c, val);
        } else {
            printf("Invalid position.\n");
        }
    }

    printf("\nOriginal Matrix:\n");
    printMatrix(mat);

    printf("\nResizing Matrix...\n");
    resize(&mat);
    printMatrix(mat);

    printf("\nEnter a value to check for duplicates: ");
    scanf("%lf", &val);
    duplicate(mat, val);

    printf("\nTransposing Matrix...\n");
    transpose(&mat);
    printMatrix(mat);

    printf("\nEnter a value to insert at new first row and column: ");
    scanf("%lf", &val);
    insertAtBeginning(&mat, val);
    printMatrix(mat);

    freeMatrix(mat);
    return 0;
}

