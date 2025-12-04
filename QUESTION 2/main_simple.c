/*
 * Simple JSON Parser - ANSI C
 * Reads a JSON file and prints the last element (Name, age)
 * Author: Solution for LLP Assignment
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE 1024
#define MAX_NAME 256

typedef struct {
    char name[MAX_NAME];
    int age;
} Person;

/* Function to extract string value from JSON field */
char* extractStringValue(const char* line, const char* key) {
    static char value[MAX_NAME];
    char searchKey[MAX_NAME];
    char* pos;
    char* start;
    char* end;
    
    sprintf(searchKey, "\"%s\"", key);
    pos = strstr(line, searchKey);
    
    if (pos == NULL) {
        return NULL;
    }
    
    /* Find the colon after the key */
    start = strchr(pos, ':');
    if (start == NULL) {
        return NULL;
    }
    
    /* Skip whitespace */
    start++;
    while (*start && isspace(*start)) {
        start++;
    }
    
    /* Check if value starts with quote */
    if (*start == '"') {
        start++;
        end = strchr(start, '"');
        if (end == NULL) {
            return NULL;
        }
        strncpy(value, start, end - start);
        value[end - start] = '\0';
        return value;
    }
    
    return NULL;
}

/* Function to extract integer value from JSON field */
int extractIntValue(const char* line, const char* key) {
    char searchKey[MAX_NAME];
    char* pos;
    char* start;
    
    sprintf(searchKey, "\"%s\"", key);
    pos = strstr(line, searchKey);
    
    if (pos == NULL) {
        return -1;
    }
    
    /* Find the colon after the key */
    start = strchr(pos, ':');
    if (start == NULL) {
        return -1;
    }
    
    /* Skip whitespace */
    start++;
    while (*start && isspace(*start)) {
        start++;
    }
    
    /* Extract number */
    return atoi(start);
}

int main(int argc, char* argv[]) {
    FILE* file;
    char line[MAX_LINE];
    char* filename = "jutxt";
    Person lastPerson = {"", -1};
    Person currentPerson = {"", -1};
    int inObject = 0;
    char* value;
    
    /* Allow filename as command line argument */
    if (argc > 1) {
        filename = argv[1];
    }
    
    /* Open the JSON file */
    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Cannot open file '%s'\n", filename);
        printf("Usage: %s [filename]\n", argv[0]);
        return 1;
    }
    
    printf("Reading JSON file: %s\n\n", filename);
    
    /* Parse the file line by line */
    while (fgets(line, sizeof(line), file) != NULL) {
        /* Check for opening brace of an object */
        if (strchr(line, '{') != NULL) {
            inObject = 1;
            currentPerson.name[0] = '\0';
            currentPerson.age = -1;
        }
        
        /* Extract Name field */
        value = extractStringValue(line, "Name");
        if (value != NULL) {
            strcpy(currentPerson.name, value);
        }
        
        /* Extract age field */
        if (strstr(line, "\"age\"") != NULL) {
            currentPerson.age = extractIntValue(line, "age");
        }
        
        /* Check for closing brace of an object */
        if (strchr(line, '}') != NULL && inObject) {
            /* Save this as potentially the last person */
            if (currentPerson.name[0] != '\0' && currentPerson.age != -1) {
                strcpy(lastPerson.name, currentPerson.name);
                lastPerson.age = currentPerson.age;
            }
            inObject = 0;
        }
    }
    
    fclose(file);
    
    /* Print the last element */
    if (lastPerson.name[0] != '\0' && lastPerson.age != -1) {
        printf("Last element in the array:\n");
        printf("Name: %s\n", lastPerson.name);
        printf("age: %d\n", lastPerson.age);
    } else {
        printf("Error: No valid person data found in the file.\n");
        return 1;
    }
    
    return 0;
}
