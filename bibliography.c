#include "bibliography.h"

void load_bibliography(const char *filename, BibEntry *entries, int *num_entries) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        *num_entries = 0;
        return;
    }
    
    char line[MAX_LINE_LEN];
    char current_entry[MAX_LINE_LEN * 10] = "";
    *num_entries = 0;
    int in_entry = 0;
    
    while (fgets(line, sizeof(line), file) && *num_entries < MAX_ENTRIES) {
        if (strstr(line, "@article") || strstr(line, "@book")) {
            in_entry = 1;
            strcpy(current_entry, line);
        } else if (in_entry) {
            strcat(current_entry, line);
            if (strchr(line, '}')) {
                // Parse the entry
                BibEntry *entry = &entries[*num_entries];
                
                // Extract title
                char *title_start = strstr(current_entry, "title = {");
                if (title_start) {
                    title_start += 8;
                    char *title_end = strchr(title_start, '}');
                    if (title_end) {
                        int len = title_end - title_start;
                        strncpy(entry->title, title_start, len);
                        entry->title[len] = '\0';
                    }
                }
                
                // Extract author
                char *author_start = strstr(current_entry, "author = {");
                if (author_start) {
                    author_start += 9;
                    char *author_end = strchr(author_start, '}');
                    if (author_end) {
                        int len = author_end - author_start;
                        strncpy(entry->author, author_start, len);
                        entry->author[len] = '\0';
                    }
                }
                
                // Extract year
                char *year_start = strstr(current_entry, "year = {");
                if (year_start) {
                    year_start += 7;
                    entry->year = atoi(year_start);
                }
                
                (*num_entries)++;
                in_entry = 0;
                current_entry[0] = '\0';
            }
        }
    }
    
    fclose(file);
}

void search_by_author(BibEntry *entries, int num_entries, const char *author) {
    printf("Searching for entries by author: %s\n", author);
    int matches = 0;
    
    for (int i = 0; i < num_entries; i++) {
        if (strstr(entries[i].author, author)) {
            printf("Found entry %d: %s\n", matches + 1, entries[i].title);
            printf("Author: %s\n", entries[i].author);
            printf("Year: %d\n\n", entries[i].year);
            matches++;
        }
    }
    
    printf("Total matches found: %d\n", matches);
}

void search_by_title(BibEntry *entries, int num_entries, const char *title) {
    printf("Searching for entries with title containing: %s\n", title);
    
    for (int i = 0; i < num_entries; i++) {
        if (strstr(entries[i].title, title)) {
            printf("Found entry: %s\n", entries[i].title);
            printf("Author: %s\n", entries[i].author);
        }
    }
}

void detect_duplicates(BibEntry *entries, int num_entries) {
    printf("Checking for duplicates in %d entries...\n", num_entries);
    
    for (int i = 0; i < num_entries; i++) {
        for (int j = i + 1; j < num_entries; j++) {
            if (strcmp(entries[i].title, entries[j].title) == 0 &&
                strcmp(entries[i].author, entries[j].author) == 0) {
                printf("[WARNING] DUPLICATE FOUND: Entry %d and Entry %d have same title and author\n", i + 1, j + 1);
                printf("   Title: \"%s\"\n", entries[i].title);
                printf("   Author: \"%s\"\n", entries[i].author);
            }
        }
    }
}

void check_missing_information(BibEntry entry) {
    printf("Checking entry: \"%s\"\n", entry.title);
    
    if (entry.year == 0) {
        printf("[WARNING] Missing required field: year\n");
    }
    if (strlen(entry.journal) == 0) {
        printf("[WARNING] Missing optional field: journal\n");
    }
} 