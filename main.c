#include <stdlib.h>
#include <stdio.h>

#define MAX_BUFFER_SIZE 32

#define len(arr) (sizeof(arr) / sizeof(arr[0]))

enum charClass {
    DoubleQuotes = 1,
    UpperCase,
    LowerCase,
    Numbers,
    SpecialSigns,
    CSigns
};

const int tableTransitions[4][7] = {
    {0, 0, 0, 0, 0, 0, 0},
    {0, 2, 0, 0, 0, 0, 0},
    {0, 3, 2, 2, 2, 2, 2},
    {0, 0, 0, 0, 0, 0, 0}
};

char *maxCSigns = {};
int currSize = 0;

char *readLine(int *nextCharIndex) {
    int maxCapacity = MAX_BUFFER_SIZE;
    int c;
    char *buffer = calloc(MAX_BUFFER_SIZE+1, sizeof(char));
    
    if (!buffer) {
        printf("Buffer memory error 1");
        exit(1);
    }
    
    printf("Write string in C with \"...\": ");
    
    // Checking each character
    while (1) {
        c = getchar();
        
        if ('\n' == c) {
            buffer[*nextCharIndex] = '\0';
            break;
        }
        
        // If buffer is not enough
        if (*nextCharIndex == maxCapacity-1) {
            maxCapacity *= 2;
            char *temp = realloc(buffer, maxCapacity * sizeof(char));
            
            if (!temp) {
                printf("Buffer memory error 2");
                exit(1);
            }
            buffer = temp;
        }
        
        buffer[(*nextCharIndex)++] = c;
    }
    
    char *finalString = realloc(buffer, ((*nextCharIndex)+1) * sizeof(char));
    if (!finalString) {
        printf("Buffer memory error 3");
        return buffer;
    }
    
    return finalString;
}

int checkDoubleQuotes(char *string, int i) {
    return 1 * ('"' == string[i]);
}

enum charClass determinedClass(char *str, int *index) {
    char charsArray[] = {' ', ',', '.', '?', '!', ':', ';', '-', '\'', '@', '#', '$', '%', '^', '&', '*', '(', ')', '_', '=', '+', '{', '}', '[', ']', '|', '/', '<', '>', '`', '~'};
    
    
    if ('"' == str[*index]) {
        return DoubleQuotes;
    }
    
    if ('A' <= str[*index] && 'Z' >= str[*index]) {
        return UpperCase;
    }
    
    if ('a' <= str[*index] && 'z' >= str[*index]) {
        return LowerCase;
    }
    
    if ('0' <= str[*index] && '9' >= str[*index]) {
        return Numbers;
    }
    
    for (int i = 0; i < sizeof(charsArray)/sizeof(charsArray[0]); i++) {
        if (charsArray[i] == str[*index]) {
            return SpecialSigns;
        }
    }
    
    if ('\\' == str[*index]) {
        switch (str[(*index) + 1 * ((*index) < MAX_BUFFER_SIZE-1)]) {
            case 'n':
            case 't':
                maxCSigns = realloc(maxCSigns, (currSize += 2) * sizeof(char));
                maxCSigns[currSize - 2] = '\\';
                maxCSigns[currSize - 1] = 't';
                return CSigns;
            case '\\':
            case '"':
                (*index)++;
                return CSigns;
        }
    }
    
    return 0;
}

int isValidString(char *string, int *opened, int size) {
    int i = 1;
    int level = 2;
    enum charClass currClass = DoubleQuotes;
    
    while (i < size) {
        
        // 2.1 Determine the class
        currClass = determinedClass(string, &i);
        
        // 2.2 Determine the next level (1-3)
        level = tableTransitions[level][currClass];
        
        if (3 == level) {
            (*opened)--;
        }
        
        if (0 == level || 0 > *opened || (3 > level && 0 >= *opened)) {
            return 1;
        }
        
        i++;
    }
    
    return 0;
}

char *addChar(char *tempStr, char c, int *currSize) {
    char *resultBuffer = realloc(tempStr, ++(*currSize) * sizeof(char));
    
    if (!resultBuffer) {
        printf("Not enough memory for showing substrings");
        return tempStr;
    }
    resultBuffer[(*currSize)-1] = c;
    
    return resultBuffer;
}

//void showSubstring(char *subString, int size) {
//    printf("\"");
//    for (int i = 0; i < size; i++) {
//        printf("%c", subString[i]);
//    }
//    printf("\"\n");
//}

//void findAllSubstrings(char *string, int size) {
//    enum charClass currClass;
//    int i = 1;
//    
//    char *tempString = NULL;
//    int tempSize = 0;
//    currClass = determinedClass(string, &i);
//    
//    while (i < size && 1 < currClass) {
//        tempString = addChar(tempString, string[i - (6 == currClass)], &tempSize);
//        if (6 == currClass) {
//            tempString = addChar(tempString, string[i], &tempSize);
//        }
//        
//        i++;
//        currClass = determinedClass(string, &i);
//    }
//    
//    if (i < size && 0 < currClass) {
//        showSubstring(tempString, tempSize);
//    }
//    free(tempString);
//}

int flag = 0;

void printLongestNTSequence(const char *str, int size) {
    int maxLen = 0, maxStart = -1;
    int currLen = 0, currStart = -1;
    int i = 0;
    
    while (i < size - 1) {
        if (!flag && str[i] == '\\' && str[i+1] == 'n') {
            if (currLen == 0) {
                currStart = i;
            }
            currLen += 2;
            i += 2;
            flag = 1;
        } else if (flag && str[i] == '\\' && str[i+1] == 't') {
            if (currLen == 0) {
                currStart = i;
            }
            currLen += 2;
            i += 2;
            flag = 0;
        } else {
            if (currLen > maxLen) {
                maxLen = currLen;
                maxStart = currStart;
            }
            currLen = 0;
            i++;
            flag = 0;
        }
    }
    // Check at end
    if (currLen > maxLen) {
        maxLen = currLen;
        maxStart = currStart;
    }
    if (maxLen > 0 && maxStart != -1) {
        printf("Longest sequence (length = %d): \"", maxLen);
        for (int j = 0; j < maxLen; ++j) {
            putchar(str[maxStart + j]);
        }
        printf("\"\n");
    } else {
        printf("No sequence found.\n");
    }
}

int main(void) {
    int codeError = 0;
    
    // Input string
    int stringSize = 0;
    char *inputString = readLine(&stringSize);
    
    // 1 -> opened
    // 0 -> closed
    int openedDoubleQuotes = 1;
    
    // 1. Checking first "
    if (!checkDoubleQuotes(inputString, 0)) {
        printf("Current string is not valid. Code error: 1\n");
        codeError = 1;
    } else {
                                                                                                                                                    
        // 2. Checking the combinations of simbols
        if (isValidString(inputString, &openedDoubleQuotes, stringSize)) {
            printf("Current string is not valid. Code error: 2\n");
            codeError = 2;
        } else {
            
            // 3. Checking on closed string with "
            if (0 != openedDoubleQuotes) {
                printf("Current string is not valid. Code error: 3\n");
                codeError = 3;
            }
        }
    }
    
    // If input string is valid
    if (!codeError) {
        printf("The string value is valid!\n");
    }
    
    // Show all substrings

    printLongestNTSequence(inputString, stringSize);

//    for (int i = !checkDoubleQuotes(inputString, 0); i < stringSize; i++) {
//        if (checkDoubleQuotes(inputString, i)) {
//            findAllSubstrings(&inputString[i], stringSize-i);
//        }
//    }
    
    // Free memory
    free(inputString);
    return codeError;
}
