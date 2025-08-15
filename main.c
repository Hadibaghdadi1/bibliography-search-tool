#include "bibliography.h"

int main(void) {
    BibEntry entries[MAX_ENTRIES];
    int num_entries = 0;
    char filename[256];
    int choice;
    char search_term[MAX_LINE_LEN];
    int year, start_year, end_year, index;

    printf("Enter bibliography file name: ");
    scanf("%255s", filename);
    getchar();  // Consume newline

    load_bibliography(filename, entries, &num_entries);
    
    if (num_entries == 0) {
        printf("No entries loaded. Please check the file name and try again.\n");
        return 1;
    }

    printf("Loaded %d entries from %s\n", num_entries, filename);

    // Initial duplicate check
    detect_duplicates(entries, num_entries);

    do {
        display_menu();
        scanf("%d", &choice);
        getchar();  // Consume newline

        switch (choice) {
            case 1:  // Search by author
                printf("Enter author name to search: ");
                fgets(search_term, sizeof(search_term), stdin);
                search_term[strcspn(search_term, "\n")] = 0;
                search_by_author(entries, num_entries, search_term);
                break;

            case 2:  // Search by title
                printf("Enter title to search: ");
                fgets(search_term, sizeof(search_term), stdin);
                search_term[strcspn(search_term, "\n")] = 0;
                search_by_title(entries, num_entries, search_term);
                break;

            case 3:  // Search by year
                printf("Enter year to search: ");
                scanf("%d", &year);
                getchar();  // Consume newline
                search_by_year(entries, num_entries, year);
                break;

            case 4:  // Search by year range
                printf("Enter start year: ");
                scanf("%d", &start_year);
                printf("Enter end year: ");
                scanf("%d", &end_year);
                getchar();  // Consume newline
                search_by_year_range(entries, num_entries, start_year, end_year);
                break;

            case 5:  // Display publication types
                display_publication_types(entries, num_entries);
                break;

            case 6:  // Display first authors alphabetically
                display_first_authors_alphabetically(entries, num_entries);
                break;

            case 7:  // Check for duplicates
                detect_duplicates(entries, num_entries);
                break;

            case 8:  // Display Harvard reference
                printf("Enter entry index (0-%d): ", num_entries - 1);
                scanf("%d", &index);
                getchar();  // Consume newline
                display_harvard_reference(entries, num_entries, index);
                break;

            case 9:  // Check missing information
                printf("Enter entry index (0-%d): ", num_entries - 1);
                scanf("%d", &index);
                getchar();  // Consume newline
                if (index >= 0 && index < num_entries) {
                    check_missing_information(entries[index]);
                } else {
                    printf("Invalid index\n");
                }
                break;

            case 10:  // Add new entry
                add_new_entry(entries, &num_entries, filename);
                break;

            case 0:  // Exit
                printf("Thank you for using the Bibliography Search Tool!\n");
                break;

            default:
                printf("Invalid choice. Please try again.\n");
        }

        if (choice != 0) {
            printf("\nPress Enter to continue...");
            getchar();
        }

    } while (choice != 0);

    // Free allocated memory for raw entries
    for (int i = 0; i < num_entries; i++) {
        free(entries[i].raw_entry);
    }

    return 0;
} 