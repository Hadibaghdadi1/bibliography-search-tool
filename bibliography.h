#ifndef BIBLIOGRAPHY_H
#define BIBLIOGRAPHY_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Maximum sizes for various fields
#define MAX_AUTHOR_LEN 256
#define MAX_TITLE_LEN 512
#define MAX_JOURNAL_LEN 256
#define MAX_URL_LEN 512
#define MAX_ENTRIES 100
#define MAX_LINE_LEN 1024

// Helper functions for string manipulation
int my_strncasecmp(const char *s1, const char *s2, size_t n);
char *my_strcasestr(const char *haystack, const char *needle);
char *my_strdup(const char *str);

// Structure to store a bibliography entry
typedef struct {
    char entry_type[20];      // article, book, inproceedings, etc.
    char entry_key[50];       // unique identifier
    char author[MAX_AUTHOR_LEN];
    char title[MAX_TITLE_LEN];
    char journal[MAX_JOURNAL_LEN];
    char url[MAX_URL_LEN];
    int year;
    int month;
    char *raw_entry;         // Store the complete raw entry for Harvard formatting
} BibEntry;

// Function declarations
void load_bibliography(const char *filename, BibEntry *entries, int *num_entries);
void search_by_author(BibEntry *entries, int num_entries, const char *author);
void search_by_title(BibEntry *entries, int num_entries, const char *title);
void search_by_year(BibEntry *entries, int num_entries, int year);
void search_by_year_range(BibEntry *entries, int num_entries, int start_year, int end_year);
void display_publication_types(BibEntry *entries, int num_entries);
void display_first_authors_alphabetically(BibEntry *entries, int num_entries);
void detect_duplicates(BibEntry *entries, int num_entries);
void display_harvard_reference(BibEntry *entries, int num_entries, int index);
void check_missing_information(BibEntry entry);
void add_new_entry(BibEntry *entries, int *num_entries, const char *filename);
void display_menu(void);

#endif // BIBLIOGRAPHY_H 