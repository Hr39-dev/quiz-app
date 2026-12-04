/*
 * C Quiz Application
 * Topics: arrays, strings, functions, pointers, files and core C concepts.
 * Question bank: 90 questions (30 Easy, 30 Medium, 30 Hard).
 *
 * Compile: gcc quiz.c -o quiz
 * Run:     ./quiz          (Windows: quiz.exe)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define TOTAL_QUESTIONS 90
#define OPTIONS 4
#define MAX_QUIZ_QUESTIONS 30

typedef struct {
    char difficulty;             /* E = Easy, M = Medium, H = Hard */
    char question[220];
    char options[OPTIONS][100];
    int correctIndex;            /* zero-based index */
} Question;

/* The complete question bank is stored in an array of structures. */
Question questionBank[TOTAL_QUESTIONS] = {
    {'E', "Which symbol ends most C statements?", {";", ":", ",", "."}, 0},
    {'E', "Which function prints output in C?", {"scanf()", "printf()", "gets()", "strlen()"}, 1},
    {'E', "Which header is needed for printf()?", {"<math.h>", "<string.h>", "<stdio.h>", "<stdlib.h>"}, 2},
    {'E', "Which type stores a whole number?", {"int", "float", "char", "double"}, 0},
    {'E', "Which operator assigns a value?", {"==", "=", "!=", "<="}, 1},
    {'E', "What is the index of the first array element?", {"1", "-1", "0", "Depends on value"}, 2},
    {'E', "Which loop checks its condition before each iteration?", {"do-while", "while", "switch", "goto"}, 1},
    {'E', "Which keyword returns a value from a function?", {"break", "continue", "return", "case"}, 2},
    {'E', "Which character starts a single-line comment?", {"//", "/*", "##", "--"}, 0},
    {'E', "Which format specifier is commonly used for int?", {"%c", "%f", "%d", "%s"}, 2},
    {'E', "Which type stores a single character?", {"string", "char", "int", "void"}, 1},
    {'E', "Which operator means logical AND?", {"&", "||", "&&", "!"}, 2},
    {'E', "Which statement selects among cases?", {"if", "switch", "for", "while"}, 1},
    {'E', "Which keyword declares a constant variable?", {"fixed", "const", "static", "define"}, 1},
    {'E', "What does an array store?", {"Only functions", "A collection of same-type elements", "Only characters", "A single pointer"}, 1},
    {'E', "Which function reads formatted input?", {"printf()", "scanf()", "puts()", "putchar()"}, 1},
    {'E', "Which header declares string functions such as strlen()?", {"<stdio.h>", "<stdlib.h>", "<string.h>", "<ctype.h>"}, 2},
    {'E', "Which operator gives the remainder?", {"/", "%", "*", "//"}, 1},
    {'E', "Which loop executes its body at least once?", {"for", "while", "do-while", "nested if"}, 2},
    {'E', "What is the value of 5 + 3 * 2?", {"16", "13", "11", "10"}, 2},
    {'E', "Which keyword exits a loop immediately?", {"stop", "exit", "break", "skip"}, 2},
    {'E', "Which keyword skips to the next loop iteration?", {"continue", "break", "return", "case"}, 0},
    {'E', "Which is the correct C entry-point function?", {"start()", "main()", "run()", "begin()"}, 1},
    {'E', "Which escape sequence represents a newline?", {"\\t", "\\0", "\\n", "\\r"}, 2},
    {'E', "Which operator compares equality?", {"=", "==", "!=", "<>"}, 1},
    {'E', "What is the usual size category of char in C?", {"One byte", "Eight bytes", "Four bytes", "Two words"}, 0},
    {'E', "Which function finds a string's length?", {"strcpy()", "strcmp()", "strlen()", "strcat()"}, 2},
    {'E', "Which keyword defines a structure?", {"record", "struct", "uniontype", "object"}, 1},
    {'E', "Which value represents a false condition in C?", {"Any nonzero value", "Zero", "-1 only", "NULL only"}, 1},
    {'E', "Which statement is used to make a decision?", {"if", "typedef", "sizeof", "include"}, 0},
    {'M', "What is the output of: int a=7; printf(\"%d\", a/2);", {"3.5", "4", "3", "2"}, 2},
    {'M', "Which function copies one string into another?", {"strcat()", "strcpy()", "strcmp()", "strlen()"}, 1},
    {'M', "What does sizeof(int) return?", {"The number of bits", "The number of bytes", "The value of an int", "Always 2"}, 1},
    {'M', "Which declaration creates an array of 10 integers?", {"int a(10);", "array int a[10];", "int a[10];", "int[10] a;"}, 2},
    {'M', "What is the output of: int x=4; x+=3; printf(\"%d\",x);", {"4", "7", "12", "3"}, 1},
    {'M', "Which pointer value indicates it points to no valid object?", {"VOID", "EMPTY", "NULL", "ZERO_PTR"}, 2},
    {'M', "What does a function prototype provide?", {"Function body", "Function declaration information", "Runtime output", "Memory allocation"}, 1},
    {'M', "Which operator accesses a structure member through a pointer?", {" . ", "->", "::", "&"}, 1},
    {'M', "What is the output of: for(int i=0;i<3;i++) printf(\"%d\",i);", {"123", "012", "0123", "321"}, 1},
    {'M', "Which function compares two strings?", {"strcmp()", "strcpy()", "strrev()", "strtok()"}, 0},
    {'M', "What is the index of the last element in int a[8]?", {"8", "7", "6", "9"}, 1},
    {'M', "Which storage class preserves a local variable between function calls?", {"auto", "register", "static", "extern"}, 2},
    {'M', "What does the expression *p mean when p is a valid pointer?", {"Address of p", "Value at the pointed location", "Size of p", "Pointer declaration"}, 1},
    {'M', "Which operator obtains the address of a variable?", {"*", "%", "&", "->"}, 2},
    {'M', "Which function allocates uninitialized memory dynamically?", {"calloc()", "malloc()", "realloc()", "free()"}, 1},
    {'M', "Which function releases dynamically allocated memory?", {"delete()", "remove()", "free()", "clear()"}, 2},
    {'M', "What does calloc() do differently from malloc()?", {"Frees memory", "Initializes allocated bytes to zero", "Allocates only characters", "Returns an integer"}, 1},
    {'M', "Which preprocessor directive includes a header?", {"#define", "#include", "#ifdef", "#pragma"}, 1},
    {'M', "What is the output of: char s[]=\"CAT\"; printf(\"%zu\",strlen(s));", {"4", "2", "3", "0"}, 2},
    {'M', "Which keyword creates an alias for a type?", {"typedef", "enum", "sizeof", "extern"}, 0},
    {'M', "Which is the correct way to declare a pointer to int?", {"int p*;", "pointer int p;", "int *p;", "*int p;"}, 2},
    {'M', "What does fgetc() return at end-of-file?", {"'\\0'", "EOF", "NULL", "0 always"}, 1},
    {'M', "Which file mode opens a file for appending?", {"\"r\"", "\"w\"", "\"a\"", "\"x\""}, 2},
    {'M', "Which function writes formatted output to a file?", {"fprintf()", "fscanf()", "fopen()", "fclose()"}, 0},
    {'M', "What is recursion?", {"A loop without a condition", "A function calling itself", "A pointer to a function", "A compile-time error"}, 1},
    {'M', "Which operator has higher precedence?", {"Addition (+)", "Multiplication (*)", "Assignment (=)", "Logical OR (||)"}, 1},
    {'M', "What does break do inside a switch?", {"Repeats the case", "Leaves the switch", "Skips one expression", "Ends the program"}, 1},
    {'M', "Which declaration defines an enumeration?", {"enum", "struct", "typedef", "union"}, 0},
    {'M', "What is the result of 10 % 3?", {"3", "1", "0", "10"}, 1},
    {'M', "Which function opens a file?", {"fopen()", "openfile()", "file()", "fread()"}, 0},
    {'H', "What is the output: int a[]={2,4,6}; int *p=a; printf(\"%d\",*(p+1));", {"2", "4", "6", "Address of a[1]"}, 1},
    {'H', "What does the C standard guarantee about sizeof(char)?", {"1 byte", "2 bytes", "4 bytes", "8 bits exactly"}, 0},
    {'H', "Which declaration is a pointer to a function taking int and returning int?", {"int *f(int);", "int (*f)(int);", "int f*(int);", "(*int f)(int);"}, 1},
    {'H', "What is the output: int x=5; printf(\"%d\", x++);", {"6", "5", "Undefined", "0"}, 1},
    {'H', "Which situation causes undefined behavior?", {"Reading an initialized int", "Accessing an array outside its bounds", "Using printf with %d and int", "Returning 0 from main"}, 1},
    {'H', "What does the volatile qualifier primarily tell the compiler?", {"Variable is constant", "Value may change unexpectedly outside ordinary program flow", "Variable is global", "Memory is dynamically allocated"}, 1},
    {'H', "What is the output: int x=3; printf(\"%d\", ++x);", {"3", "4", "2", "Undefined"}, 1},
    {'H', "Which function changes the size of an allocated memory block?", {"malloc()", "calloc()", "realloc()", "memset()"}, 2},
    {'H', "What does the expression *(arr + i) access?", {"The address of arr[i]", "The value of arr[i]", "The size of arr", "The next array"}, 1},
    {'H', "Which is true about a union?", {"All members have separate storage", "Members share the same storage area", "It cannot contain integers", "It is identical to an array"}, 1},
    {'H', "What is the output: int a=9,b=4; printf(\"%d\",a/b);", {"2.25", "2", "3", "1"}, 1},
    {'H', "Which header declares the qsort() function?", {"<stdio.h>", "<string.h>", "<stdlib.h>", "<math.h>"}, 2},
    {'H', "What does the restrict keyword communicate?", {"Pointer is read-only", "Pointer is volatile", "A restricted aliasing promise for an object access", "Pointer is always NULL"}, 2},
    {'H', "Which function reads a block of data from a file?", {"fwrite()", "fread()", "fprintf()", "fseek()"}, 1},
    {'H', "What does fseek(fp,0,SEEK_END) do?", {"Moves to file start", "Moves to file end", "Closes the file", "Deletes the file"}, 1},
    {'H', "What is the result type of the sizeof operator?", {"int", "long", "size_t", "char"}, 2},
    {'H', "Which statement about an uninitialized automatic local variable is correct?", {"It is always zero", "It has an indeterminate value", "It is always NULL", "It equals the previous local variable"}, 1},
    {'H', "What does the preprocessor do with #define?", {"Executes a function", "Performs macro substitution", "Allocates heap memory", "Declares a structure"}, 1},
    {'H', "Which declaration creates a constant pointer to int?", {"const int *p", "int * const p", "const int const *p", "int const p*"}, 1},
    {'H', "What does strcmp(a,b) return when strings are equal?", {"1", "-1", "0", "EOF"}, 2},
    {'H', "Which function tokenizes a string using delimiters?", {"strtok()", "strchr()", "strstr()", "strncpy()"}, 0},
    {'H', "What is the output: int x=1; printf(\"%d\", x<<3);", {"3", "4", "8", "9"}, 2},
    {'H', "Which bitwise operator toggles selected bits?", {"&", "|", "^", "~"}, 2},
    {'H', "What does a dangling pointer refer to?", {"A valid stack variable", "Memory whose lifetime has ended or is no longer valid", "A null pointer only", "A function parameter"}, 1},
    {'H', "Which is the safest general check after malloc()?", {"Compare pointer with 0.5", "Check whether the returned pointer is NULL", "Call free() immediately", "Use sizeof(pointer)"}, 1},
    {'H', "What does the static keyword at file scope give a function?", {"External linkage", "Internal linkage", "Dynamic storage duration", "Automatic storage duration"}, 1},
    {'H', "Which declaration represents an array of 5 pointers to char?", {"char (*p)[5];", "char *p[5];", "char p*[5];", "char[5] *p;"}, 1},
    {'H', "What does memmove() support that memcpy() does not?", {"Copying integers only", "Overlapping source and destination regions", "Null-terminated strings only", "Dynamic allocation"}, 1},
    {'H', "Which standard macro is commonly used to indicate end-of-file?", {"NULL", "EOF", "END", "FEOF"}, 1},
    {'H', "What does the expression (x & 1) test for with an integer x?", {"Whether x is negative", "Whether x is odd", "Whether x is prime", "Whether x is zero"}, 1},
};

void shuffleQuestions(Question arr[], int n) {
    for (int i = n - 1; i > 0; --i) {
        int j = rand() % (i + 1);
        Question temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

void shuffleOptions(Question *q) {
    for (int i = OPTIONS - 1; i > 0; --i) {
        int j = rand() % (i + 1);
        char temp[100];
        strcpy(temp, q->options[i]);
        strcpy(q->options[i], q->options[j]);
        strcpy(q->options[j], temp);

        if (q->correctIndex == i)
            q->correctIndex = j;
        else if (q->correctIndex == j)
            q->correctIndex = i;
    }
}

/* Read a line safely, then convert it to an integer. */
int readChoice(const char *message, int min, int max) {
    char input[80];
    char *end;
    long value;

    while (1) {
        printf("%s", message);
        if (!fgets(input, sizeof(input), stdin)) {
            printf("\nInput ended. Exiting.\n");
            exit(0);
        }

        value = strtol(input, &end, 10);
        while (*end == ' ' || *end == '\t' || *end == '\n' || *end == '\r')
            end++;

        if (end != input && *end == '\0' && value >= min && value <= max)
            return (int)value;

        printf("Please enter a number from %d to %d.\n", min, max);
    }
}

void showWelcome(void) {
    printf("\n====================================================\n");
    printf("                 C QUIZ CHALLENGE                  \n");
    printf("====================================================\n");
    printf("Test your C programming knowledge across three levels.\n");
    printf("Choose a difficulty and decide how many questions to play.\n");
    printf("Your score and answer summary appear only at the end.\n");
}

int main(void) {
    Question selected[MAX_QUIZ_QUESTIONS];
    int selectedCount = 0;
    int score = 0;
    int difficultyChoice, quizLength;
    char level;
    const char *levelName;
    int totalForLevel = 0;

    srand((unsigned int)time(NULL));
    showWelcome();

    printf("\nDIFFICULTY LEVELS\n");
    printf("1. Easy   - Basic C syntax, variables, loops and arrays\n");
    printf("2. Medium - Functions, strings, pointers and file handling\n");
    printf("3. Hard   - Advanced pointers, memory and C behavior\n");
    difficultyChoice = readChoice("\nSelect difficulty (1-3): ", 1, 3);

    if (difficultyChoice == 1) {
        level = 'E';
        levelName = "Easy";
    } else if (difficultyChoice == 2) {
        level = 'M';
        levelName = "Medium";
    } else {
        level = 'H';
        levelName = "Hard";
    }

    for (int i = 0; i < TOTAL_QUESTIONS; ++i) {
        if (questionBank[i].difficulty == level)
            totalForLevel++;
    }

    printf("\nYou selected: %s\n", levelName);
    printf("Questions available at this level: %d\n", totalForLevel);
    printf("\nQUIZ LENGTH\n");
    printf("1. 10 questions  (Quick round)\n");
    printf("2. 15 questions  (Standard round)\n");
    printf("3. 20 questions  (Challenge round)\n");
    printf("4. 30 questions  (Full level)\n");
    switch (readChoice("Choose quiz length (1-4): ", 1, 4)) {
        case 1: quizLength = 10; break;
        case 2: quizLength = 15; break;
        case 3: quizLength = 20; break;
        default: quizLength = 30;
    }

    /* Copy only the chosen difficulty into a temporary array. */
    for (int i = 0; i < TOTAL_QUESTIONS; ++i) {
        if (questionBank[i].difficulty == level)
            selected[selectedCount++] = questionBank[i];
    }

    /* Randomize question order, then take the requested number. */
    shuffleQuestions(selected, selectedCount);

    printf("\n====================================================\n");
    printf("                 QUIZ STARTED                      \n");
    printf("====================================================\n");
    printf("Difficulty : %s\n", levelName);
    printf("Questions  : %d\n", quizLength);
    printf("Scoring    : 1 point for each correct answer\n");
    printf("Note       : The score will not appear between questions.\n");

    for (int i = 0; i < quizLength; ++i) {
        char answer;
        shuffleOptions(&selected[i]);

        printf("\n----------------------------------------------------\n");
        printf("Question %d of %d\n", i + 1, quizLength);
        printf("%s\n\n", selected[i].question);

        for (int j = 0; j < OPTIONS; ++j)
            printf("  %c. %s\n", 'A' + j, selected[i].options[j]);

        while (1) {
            printf("\nYour answer (A-D): ");
            if (scanf(" %c", &answer) != 1) {
                printf("Unable to read input. Exiting.\n");
                return 1;
            }
            /* Consume the rest of the input line. */
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}

            if (answer >= 'a' && answer <= 'd')
                answer = (char)(answer - 'a' + 'A');

            if (answer >= 'A' && answer <= 'D')
                break;

            printf("Invalid choice. Please enter A, B, C or D.\n");
        }

        if (answer - 'A' == selected[i].correctIndex) {
            score++;
        }
        /* Deliberately do not show correctness or score here. */
    }

    /* Final result is displayed only after the complete quiz. */
    printf("\n\n====================================================\n");
    printf("                  QUIZ COMPLETED                   \n");
    printf("====================================================\n");
    printf("Difficulty       : %s\n", levelName);
    printf("Questions played : %d\n", quizLength);
    printf("Correct answers  : %d\n", score);
    printf("Incorrect answers: %d\n", quizLength - score);
    printf("Final score      : %d / %d\n", score, quizLength);
    printf("Percentage       : %.2f%%\n", (score * 100.0) / quizLength);

    if (score == quizLength)
        printf("Performance      : Excellent! A perfect round.\n");
    else if (score >= (quizLength * 3) / 4)
        printf("Performance      : Very good work. Keep it up!\n");
    else if (score >= quizLength / 2)
        printf("Performance      : Good effort. A little more practice will help.\n");
    else
        printf("Performance      : Keep practising. You can improve with each round.\n");

    printf("====================================================\n");
    printf("Thank you for playing the C Quiz Challenge!\n\n");

    return 0;
}
