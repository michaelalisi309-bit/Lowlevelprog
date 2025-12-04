/*
 * Advanced JSON Parser - ANSI C
 * Reads a JSON file and prints the last element (Name, age)
 * Features: Better error handling, memory efficient, supports various formats
 * Author: Solution for LLP Assignment
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BUFFER_SIZE 4096
#define MAX_NAME_LENGTH 256

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
    int valid;
} PersonData;

/* Remove leading and trailing whitespace */
void trim(char* str) {
    char* start = str;
    char* end;
    
    /* Trim leading space */
    while (isspace((unsigned char)*start)) {
        start++;
    }
    
    if (*start == 0) {
        *str = 0;
        return;
    }
    
    /* Trim trailing space */
    end = start + strlen(start) - 1;
    while (end > start && isspace((unsigned char)*end)) {
        end--;
    }
    
    /* Write new null terminator */
    end[1] = '\0';
    
    /* Move trimmed string to beginning */
    if (start != str) {
        memmove(str, start, strlen(start) + 1);
    }
}

/* Extract value after a key in JSON format */
int getJsonValue(const char* line, const char* key, char* value, int maxLen) {
    char pattern[MAX_NAME_LENGTH];
    const char* pos;
    const char* valStart;
    const char* valEnd;
    int len;
    
    /* Create search pattern: "key" */
    sprintf(pattern, "\"%s\"", key);
    pos = strstr(line, pattern);
    
    if (!pos) {
        return 0;
    }
    
    /* Find colon */
    valStart = strchr(pos, ':');
    if (!valStart) {
        return 0;
    }
    valStart++;
    
    /* Skip whitespace */
    while (*valStart && isspace((unsigned char)*valStart)) {
        valStart++;
    }
    
    if (*valStart == '"') {
        /* String value */
        valStart++;
        valEnd = strchr(valStart, '"');
        if (!valEnd) {
            return 0;
        }
        len = valEnd - valStart;
        if (len >= maxLen) {
            len = maxLen - 1;
        }
        strncpy(value, valStart, len);
        value[len] = '\0';
        return 1;
    } else if (isdigit((unsigned char)*valStart) || *valStart == '-') {
        /* Numeric value */
        valEnd = valStart;
        while (*valEnd && (isdigit((unsigned char)*valEnd) || *valEnd == '-' || *valEnd == '.')) {
            valEnd++;
        }
        len = valEnd - valStart;
        if (len >= maxLen) {
            len = maxLen - 1;
        }
        strncpy(value, valStart, len);
        value[len] = '\0';
        return 1;
    }
    
    return 0;
}

/* Parse JSON file and find last person */
int parseJsonFile(const char* filename, PersonData* lastPerson) {
    FILE* file;
    char* buffer;
    long fileSize;
    char* pos;
    char* objStart;
    char* objEnd;
    char tempValue[MAX_NAME_LENGTH];
    PersonData currentPerson;
    int found = 0;
    
    /* Open file */
    file = fopen(filename, "rb");
    if (!file) {
        return 0;
    }
    
    /* Get file size */
    fseek(file, 0, SEEK_END);
    fileSize = ftell(file);
    fseek(file, 0, SEEK_SET);
    
    /* Allocate buffer */
    buffer = (char*)malloc(fileSize + 1);
    if (!buffer) {
        fclose(file);
        return 0;
    }
    
    /* Read entire file */
    if (fread(buffer, 1, fileSize, file) != fileSize) {
        free(buffer);
        fclose(file);
        return 0;
    }
    buffer[fileSize] = '\0';
    fclose(file);
    
    /* Find objects in array */
    pos = buffer;
    while ((objStart = strchr(pos, '{')) != NULL) {
        objEnd = strchr(objStart, '}');
        if (!objEnd) {
            break;
        }
        
        /* Extract this object */
        *objEnd = '\0';
        
        /* Initialize current person */
        currentPerson.valid = 0;
        currentPerson.name[0] = '\0';
        currentPerson.age = -1;
        
        /* Try to extract Name */
        if (getJsonValue(objStart, "Name", tempValue, sizeof(tempValue))) {
            strcpy(currentPerson.name, tempValue);
        }
        
        /* Try to extract age */
        if (getJsonValue(objStart, "age", tempValue, sizeof(tempValue))) {
            currentPerson.age = atoi(tempValue);
        }
        
        /* Check if we got both fields */
        if (currentPerson.name[0] != '\0' && currentPerson.age >= 0) {
            currentPerson.valid = 1;
            *lastPerson = currentPerson;
            found = 1;
        }
        
        *objEnd = '}';
        pos = objEnd + 1;
    }
    
    free(buffer);
    return found;
}

int main(int argc, char* argv[]) {
    PersonData lastPerson;
    const char* filename = "jutxt";
    
    /* Check command line arguments */
    if (argc > 1) {
        filename = argv[1];
    }
    
    printf("===========================================\n");
    printf("  JSON Last Element Extractor\n");
    printf("  ANSI C Implementation\n");
    printf("===========================================\n\n");
    
    printf("Reading file: %s\n", filename);
    
    /* Initialize */
    lastPerson.valid = 0;
    lastPerson.name[0] = '\0';
    lastPerson.age = -1;
    
    /* Parse the JSON file */
    if (!parseJsonFile(filename, &lastPerson)) {
        printf("\nError: Failed to read or parse the file '%s'\n", filename);
        printf("Please ensure:\n");
        printf("  1. The file exists\n");
        printf("  2. The file contains valid JSON with Name and age fields\n");
        printf("\nUsage: %s [filename]\n", argv[0]);
        return 1;
    }
    
    /* Check if we found valid data */
    if (!lastPerson.valid) {
        printf("\nError: No valid entries found with both Name and age fields.\n");
        return 1;
    }
    
    /* Print the result */
    printf("\n===========================================\n");
    printf("  LAST ELEMENT IN ARRAY:\n");
    printf("===========================================\n");
    printf("Name: %s\n", lastPerson.name);
    printf("age: %d\n", lastPerson.age);
    printf("===========================================\n");
    
    return 0;
}
