#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLS 20
#define MAX_ROWS 100
#define MAX_CELL_LEN 100

// Function to print the parsed CSV data as a formatted table
void displayTable(char headers[MAX_COLS][MAX_CELL_LEN], char data[MAX_ROWS][MAX_COLS][MAX_CELL_LEN], int rows, int cols) {
    int colWidths[MAX_COLS] = {0};
    int totalWidth = 0;

    // 1. Determine the maximum width for each column
    for (int j = 0; j < cols; j++) {
        colWidths[j] = strlen(headers[j]);
        for (int i = 0; i < rows; i++) {
            int len = strlen(data[i][j]);
            if (len > colWidths[j]) {
                colWidths[j] = len;
            }
        }
    }

    // 2. Print the header
    for (int j = 0; j < cols; j++) {
        printf("| %-*s ", colWidths[j], headers[j]);
        totalWidth += colWidths[j] + 4;
    }
    printf("|\n");

    // 3. Print the separator line
    for (int i = 0; i < totalWidth - 1; i++) {
        printf("-");
    }
    printf("\n");

    // 4. Print the data rows
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("| %-*s ", colWidths[j], data[i][j]);
        }
        printf("|\n");
    }
}

int main() {
    char filename[100];
    char headers[MAX_COLS][MAX_CELL_LEN];
    char data[MAX_ROWS][MAX_COLS][MAX_CELL_LEN];
    int rowCount = 0;
    int colCount = 0;

    printf("Enter the CSV filename to parse: ");
    scanf("%99s", filename);

    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    char line[1024];

    // Read header line
    if (fgets(line, sizeof(line), file)) {
        line[strcspn(line, "\n")] = 0; // Remove newline
        char *token = strtok(line, ",");
        while (token && colCount < MAX_COLS) {
            strcpy(headers[colCount++], token);
            token = strtok(NULL, ",");
        }
    }

    // Read data rows
    while (fgets(line, sizeof(line), file) && rowCount < MAX_ROWS) {
        line[strcspn(line, "\n")] = 0;
        char *token = strtok(line, ",");
        int currentCol = 0;
        while (token && currentCol < colCount) {
            strcpy(data[rowCount][currentCol++], token);
            token = strtok(NULL, ",");
        }
        rowCount++;
    }
    fclose(file);

    if (rowCount > 0) {
        printf("\nSuccessfully parsed %d rows and %d columns.\n\n", rowCount, colCount);
        displayTable(headers, data, rowCount, colCount);
    } else {
        printf("No data found in the file or file is empty.\n");
    }

    return 0;
}