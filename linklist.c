#include <stdio.h>
#include <stdlib.h>

// Node structure
typedef struct node {
    int row, col;
    double value;
    struct node* nextRow;
    struct node* nextCol;
} node;

// Matrix structure
typedef struct matrix {
    node** rowHeads;
    node** colHeads;
    int rows, cols;
} matrix;

// Initialize matrix
matrix* createMatrix(int rows, int cols) {
    matrix* M = malloc(sizeof(matrix));
    if (!M) return NULL;
    M->rows = rows;
    M->cols = cols;
    M->rowHeads = calloc(rows, sizeof(node*));
    M->colHeads = calloc(cols, sizeof(node*));
    return (M->rowHeads && M->colHeads) ? M : NULL;
}

// Insert node
void insert(matrix* M, int row, int col, double value) {
    node* newNode = malloc(sizeof(node));
    if (!newNode) return;
    newNode->row = row;
    newNode->col = col;
    newNode->value = value;
    newNode->nextRow = M->rowHeads[row];
    newNode->nextCol = M->colHeads[col];
    M->rowHeads[row] = newNode;
    M->colHeads[col] = newNode;
}

// Insert new row and column at the beginning
void insertAtBeginning(matrix** M, double value) {
    matrix* newM = createMatrix((*M)->rows + 1, (*M)->cols + 1);
    if (!newM) return;
    
    insert(newM, 0, 0, value);
    
    for (int i = 0; i < (*M)->rows; i++) {
        for (node* n = (*M)->rowHeads[i]; n; n = n->nextRow) {
            insert(newM, n->row + 1, n->col + 1, n->value);
        }
    }
    
    free(*M);
    *M = newM;
}

// Check duplicate
int contains(matrix* M, double value) {
    for (int i = 0; i < M->rows; i++) {
        for (node* n = M->rowHeads[i]; n; n = n->nextRow)
            if (n->value == value) return 1;
    }
    return 0;
}

// Resize matrix
int resize(matrix** M) {
    matrix* newM = createMatrix((*M)->rows * 2, (*M)->cols * 2);
    if (!newM) return 1;
    for (int i = 0; i < (*M)->rows; i++)
        for (node* n = (*M)->rowHeads[i]; n; n = n->nextRow)
            insert(newM, n->row, n->col, n->value);
    free(*M);
    *M = newM;
    return 0;
}

// Transpose matrix
int transpose(matrix** M) {
    matrix* newM = createMatrix((*M)->cols, (*M)->rows);
    if (!newM) return 1;
    for (int i = 0; i < (*M)->rows; i++)
        for (node* n = (*M)->rowHeads[i]; n; n = n->nextRow)
            insert(newM, n->col, n->row, n->value);
    free(*M);
    *M = newM;
    return 0;
}

// Print matrix
void printMatrix(matrix* M) {
    printf("Sparse Matrix:\n");
    for (int i = 0; i < M->rows; i++) {
        for (int j = 0; j < M->cols; j++) {
            int found = 0;
            for (node* n = M->rowHeads[i]; n; n = n->nextRow) {
                if (n->col == j) {
                    printf("%.2lf ", n->value);
                    found = 1;
                    break;
                }
            }
            if (!found) printf("0.00 ");
        }
        printf("\n");
    }
}

// Main function to take user input
int main() {
    int rows, cols, n, row, col;
    double value;

    printf("Enter number of rows and columns: ");
    scanf("%d %d", &rows, &cols);

    matrix* M = createMatrix(rows, cols);
    if (!M) {
        printf("Failed to create matrix\n");
        return 1;
    }

    printf("Enter number of nonzero elements: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("Enter row, column, and value: ");
        scanf("%d %d %lf", &row, &col, &value);
        insert(M, row, col, value);
    }

    printf("Original Matrix:\n");
    printMatrix(M);

    printf("Enter value to search: ");
    scanf("%lf", &value);
    printf("Value %.2lf exists: %d\n", value, contains(M, value));

    printf("Resizing matrix...\n");
    resize(&M);
    printMatrix(M);

    printf("Transposing matrix...\n");
    transpose(&M);
    printMatrix(M);
       
   
        printf("Enter value at the beginning: ");
        scanf("%lf", &value);
        insertAtBeginning(&M, value);
        printMatrix(M);
  

    printf("Operations completed successfully.\n");
    return 0;
}

