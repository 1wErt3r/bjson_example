/*
 * BJSON Parser Example
 * Demonstrates various features of the Haiku BJSON parser library
 */

#include <private/shared/Json.h>
#include <private/shared/JsonEvent.h>
#include <private/shared/JsonEventListener.h>
#include <DataIO.h>
#include <Message.h>
#include <String.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stack>


// Custom DataIO implementation for reading from FILE*
class FileDataIO : public BDataIO {
public:
    FileDataIO(FILE* file) : fFile(file) {}
    
    ssize_t Read(void* buffer, size_t size) {
        return fread(buffer, 1, size, fFile);
    }
    
    ssize_t Write(const void* buffer, size_t size) {
        return fwrite(buffer, 1, size, fFile);
    }

private:
    FILE* fFile;
};


// Enhanced JSON event listener that prints structured output
class StructuredJsonListener : public BPrivate::BJsonEventListener {
public:
    StructuredJsonListener() : fIndentLevel(0), fInArray(false) {}
    
    void Complete() {
        printf("\n[Parsing complete]\n");
    }
    
    void HandleError(status_t status, int32 line, const char* message) {
        fprintf(stderr, "\n[ERROR] at line %d: %s (status: %s)\n", 
                line, message, strerror(status));
        exit(EXIT_FAILURE);
    }
    
    bool Handle(const BPrivate::BJsonEvent& event) {
        switch (event.EventType()) {
            case B_JSON_OBJECT_START:
                if (!fInArray) PrintIndent();
                printf("{\n");
                fIndentLevel++;
                fInArray = false;
                break;
                
            case B_JSON_OBJECT_END:
                fIndentLevel--;
                PrintIndent();
                printf("}");
                fInArray = false;
                break;
                
            case B_JSON_OBJECT_NAME:
                PrintIndent();
                printf("\"%s\": ", event.Content());
                break;
                
            case B_JSON_ARRAY_START:
                printf("[\n");
                fIndentLevel++;
                fInArray = true;
                break;
                
            case B_JSON_ARRAY_END:
                fIndentLevel--;
                PrintIndent();
                printf("]");
                fInArray = false;
                break;
                
            case B_JSON_STRING:
                if (fInArray) PrintIndent();
                printf("\"%s\"", event.Content());
                if (fInArray) printf(",\n");
                break;
                
            case B_JSON_NUMBER:
                if (fInArray) PrintIndent();
                printf("%s", event.Content());
                if (fInArray) printf(",\n");
                break;
                
            case B_JSON_TRUE:
                if (fInArray) PrintIndent();
                printf("true");
                if (fInArray) printf(",\n");
                break;
                
            case B_JSON_FALSE:
                if (fInArray) PrintIndent();
                printf("false");
                if (fInArray) printf(",\n");
                break;
                
            case B_JSON_NULL:
                if (fInArray) PrintIndent();
                printf("null");
                if (fInArray) printf(",\n");
                break;
        }
        
        // Add comma and newline after values in objects
        if (!fInArray && 
            (event.EventType() == B_JSON_STRING ||
             event.EventType() == B_JSON_NUMBER ||
             event.EventType() == B_JSON_TRUE ||
             event.EventType() == B_JSON_FALSE ||
             event.EventType() == B_JSON_NULL ||
             event.EventType() == B_JSON_OBJECT_END ||
             event.EventType() == B_JSON_ARRAY_END)) {
            printf(",\n");
        }
        
        return true;
    }

private:
    void PrintIndent() {
        for (int i = 0; i < fIndentLevel; i++) {
            printf("  ");
        }
    }
    
    int fIndentLevel;
    bool fInArray;
};


// Statistics collector listener
class JsonStatsListener : public BPrivate::BJsonEventListener {
public:
    JsonStatsListener() 
        : fObjectCount(0), fArrayCount(0), fStringCount(0), 
          fNumberCount(0), fBoolCount(0), fNullCount(0), fDepth(0), fMaxDepth(0) {}
    
    void Complete() {
        printf("\n=== JSON Statistics ===\n");
        printf("Objects: %d\n", fObjectCount);
        printf("Arrays: %d\n", fArrayCount);
        printf("Strings: %d\n", fStringCount);
        printf("Numbers: %d\n", fNumberCount);
        printf("Booleans: %d\n", fBoolCount);
        printf("Nulls: %d\n", fNullCount);
        printf("Max nesting depth: %d\n", fMaxDepth);
        printf("=====================\n");
    }
    
    void HandleError(status_t status, int32 line, const char* message) {
        fprintf(stderr, "[Stats] Error at line %d: %s (status: %s)\n", 
                line, message, strerror(status));
    }
    
    bool Handle(const BPrivate::BJsonEvent& event) {
        switch (event.EventType()) {
            case B_JSON_OBJECT_START:
                fObjectCount++;
                fDepth++;
                if (fDepth > fMaxDepth) fMaxDepth = fDepth;
                break;
            case B_JSON_OBJECT_END:
                fDepth--;
                break;
            case B_JSON_ARRAY_START:
                fArrayCount++;
                fDepth++;
                if (fDepth > fMaxDepth) fMaxDepth = fDepth;
                break;
            case B_JSON_ARRAY_END:
                fDepth--;
                break;
            case B_JSON_STRING:
            case B_JSON_OBJECT_NAME:
                fStringCount++;
                break;
            case B_JSON_NUMBER:
                fNumberCount++;
                break;
            case B_JSON_TRUE:
            case B_JSON_FALSE:
                fBoolCount++;
                break;
            case B_JSON_NULL:
                fNullCount++;
                break;
        }
        return true;
    }

private:
    int fObjectCount, fArrayCount, fStringCount, fNumberCount, fBoolCount, fNullCount;
    int fDepth, fMaxDepth;
};


// Main program demonstrating different parsing modes
int main(int argc, char* argv[]) {
    const char* mode = "pretty";
    const char* filename = NULL;
    
    // Parse command line arguments
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--stats") == 0) {
            mode = "stats";
        } else if (strcmp(argv[i], "--message") == 0) {
            mode = "message";
        } else if (strcmp(argv[i], "--pretty") == 0) {
            mode = "pretty";
        } else if (strcmp(argv[i], "--help") == 0 || strcmp(argv[i], "-h") == 0) {
            printf("BJSON Parser Example\n");
            printf("Usage: %s [options] [file]\n", argv[0]);
            printf("Options:\n");
            printf("  --pretty   Pretty print the JSON (default)\n");
            printf("  --stats    Show JSON statistics\n");
            printf("  --message  Parse to BMessage and display\n");
            printf("  --help     Show this help\n");
            printf("\nIf no file is specified, reads from stdin.\n");
            printf("\nExample JSON input:\n");
            printf("  {\"name\": \"Haiku\", \"version\": 1, \"features\": [\"modern\", \"fast\"]}\n");
            return 0;
        } else if (argv[i][0] != '-') {
            filename = argv[i];
        }
    }
    
    FILE* input = filename ? fopen(filename, "r") : stdin;
    if (!input) {
        fprintf(stderr, "Error: Cannot open file '%s'\n", filename);
        return 1;
    }
    
    if (strcmp(mode, "message") == 0) {
        // Read entire input for BMessage parsing
        fseek(input, 0, SEEK_END);
        long size = ftell(input);
        fseek(input, 0, SEEK_SET);
        
        char* buffer = (char*)malloc(size + 1);
        fread(buffer, 1, size, input);
        buffer[size] = '\0';
        
        BMessage message;
        status_t result = BJson::Parse(buffer, size, message);
        
        if (result == B_OK) {
            printf("Successfully parsed to BMessage:\n");
            message.PrintToStream();
        } else {
            fprintf(stderr, "Failed to parse to BMessage: %s\n", strerror(result));
        }
        
        free(buffer);
    } else {
        // Use streaming parser
        FileDataIO dataIO(input);
        
        if (strcmp(mode, "stats") == 0) {
            JsonStatsListener listener;
            BJson::Parse(&dataIO, &listener);
        } else {
            StructuredJsonListener listener;
            printf("Parsed JSON:\n");
            BJson::Parse(&dataIO, &listener);
        }
    }
    
    if (input != stdin) {
        fclose(input);
    }
    
    return 0;
}