//-----------------------------------------------------------------------------||
// Developed By:- Pratik Patil, Keeran Dhami, Sanjeev Kumar, Ishaan Karnani    ||
// Last Edited:- 3/12/24 at 23:51                                              ||
// Version:- 5                                                                 ||
//-----------------------------------------------------------------------------||


/*
-> stdio.h: Provides standard input and output functions (printf(), scanf(), fopen(), etc.).
-> printf(string or type,variable) ; for printing the output
-> scanf(type,variable) ; for taking the input
-> fopen(file_name,file_mode) ; for opening the file with specific permission
*/ 
#include <stdio.h>


/*
-> string.h: Includes string manipulation functions (strcmp etc.).
-> strcmp(const char *str1, const char *str2) ; to compare the two string lexicographically with respect to dictionary order.
*/
#include <string.h>


// Define constants for memory pool size and maximum range for metadata tracking
/*
-> defining the const variable for memory pool with 100 value.
-> #define defines the constant variable for global use in our program
*/
#define MEMORY_POOL 100



/*
-> defining the const variable for maximum range for my allocated and unallocated array in metadata.
-> MAX_RANGES for the allocated array: 100 (one range per block if all are individually allocated).
-> MAX_RANGES for the unallocated array: 50 (in case when each alternate(leaving adjacent) individual
block is allocated so, in between single blocks will be unallocated) 
-> These both scenario shows the worst cases in allocated and unallocated list.
-> just for the conveniece and one constant value giving the 100 range to each, but allocated needs 100, and unallocated
only needs 50 according to their worst cases.
*/
#define MAX_RANGE 100




// Metadata arrays for allocated and unallocated memory ranges
/*
-> creating the 2d array.
-> creating the allocated and unallocated 2d dimensional arrays.
-> These both array tracks the pairs as [start - end] of memory address.
*/
int allocated[MAX_RANGE][2];
int unallocated[MAX_RANGE][2];



// Counters for allocated and unallocated ranges
/*
-> creating the variable for taking the count of pairs in allocated and unallocated array
-> basically counting the ranges or our arrays.
*/
int allocated_count = 0;
int unallocated_count = 1;



// Function prototypes
void initialize_memory();
void allocate_memory(int size);
void free_memory(int start, int size);
void compact();
void save_state(const char *filename);
void load_state(const char *filename);
void print_table(const char *label, int ranges[MAX_RANGE][2], int count);
void print_map();
int main();




/* 
-> creating the function for the intialization of memory with the 100 sized fixed memory pool.
*/
void initialize_memory() {
    unallocated[0][0] = 0;               // Start address of the first unallocated block
    unallocated[0][1] = MEMORY_POOL - 1; // End address of the first unallocated block
    printf("Memory initialized with %d blocks.\n", MEMORY_POOL);
}



/* 
-> creating a function to allocate memory.
*/
void allocate_memory(int size) {
    for (int i = 0; i < unallocated_count; i++) {
        int start = unallocated[i][0];
        int end = unallocated[i][1];
        int available = end - start + 1; // adding 1 to convert the digits according to 100 size

        if (available >= size) {
             // allocating memory to the allocate list
            allocated[allocated_count][0] = start;
            allocated[allocated_count][1] = start + size - 1;  // here we are adding the allocated elemented in the allocated list as the range
            allocated_count++;   // incrementing the allocated count to tell that memory got allocated



/* 
-> this is the if condition, if the unallocated memory block got consumed fully by allocated memory range then 
to remove that particular memory range from the unallocated section.
*/
            if (available == size) {
               // so, here we are shifting all the element to forward of the unallocated list, to remove the allocated range from the unallocated list
                for (int j = i; j < unallocated_count - 1; j++) {
                    unallocated[j][0] = unallocated[j + 1][0];
                    unallocated[j][1] = unallocated[j + 1][1];
                }
                unallocated_count--;
            } else {
                // updating the unallocated range here
                unallocated[i][0] += size;
            }

            printf("Allocated %d blocks starting at %d.\n", size, start);
            print_map();
            return;
        }
    }
    printf("Error: Not enough contiguous memory available to allocate %d blocks.\n", size);
}




/* 
-> creating a function to free memory.
*/
void free_memory(int start, int size) {

    // creating a variable to store the end range
    int end = start + size - 1;

    for (int i = 0; i < allocated_count; i++) {

         // check the given range is there in the allocated list

        if (allocated[i][0] == start && allocated[i][1] == end) {
            // Add freed range to unallocated list

            unallocated[unallocated_count][0] = start;
            unallocated[unallocated_count][1] = end;
            unallocated_count++;

           // so, here we are shifting all the element to forward of the allocated list, to remove the freed allocated range from the allocated list
        
            for (int j = i; j < allocated_count - 1; j++) {
                allocated[j][0] = allocated[j + 1][0];
                allocated[j][1] = allocated[j + 1][1];
            }
            allocated_count--;

            printf("Freed %d blocks starting at %d.\n", size, start);
            print_map();
            return;
        }
    }
    printf("Error: No matching allocated range found to free.\n");
}



/*
-> creating a function for defragmentation of memory blocks
*/
void compact() {

    // keeping a current variable to update the starting range of unallocated, and update the starting value of each allocated block
   
    int current = 0;

    // using the for loop to update the allocated list
    for (int i = 0; i < allocated_count; i++) {
        int size = allocated[i][1] - allocated[i][0] + 1;
        allocated[i][0] = current;
        allocated[i][1] = current + size - 1;
        current += size;
    }

    if (current == MEMORY_POOL) {
          // unallocate list is empty in this case
        unallocated_count = 0;
    } else {
        // redefine the memory
        unallocated_count = 1;   // redefine the unallocated count to one, as unallocated memory is contiguous

        // assigning the memory to unallocated list
        unallocated[0][0] = current;
        unallocated[0][1] = MEMORY_POOL - 1;
    }

    printf("Memory compacted.\n");
    print_map();
}




/*
-> creating function to save the memory state
*/
void save_state(const char *filename) {


      /*
    -> A FILE object is a structure defined in the C standard library to manage file-related operations.
    -> When you open a file, you create a FILE object to represent it in memory.
    -> filename: The name (and path, if needed) of the file you want to open.
    -> mode: A string specifying what you want to do with the file.
    -> fopen(), On success: Returns a pointer to the FILE object. On failure: Returns NULL.
    -> as it returns the pointer we have to save the pointer in the pointer variable.
    */


    FILE *file = fopen(filename, "w");   // here mode is writing the file


     /*
   -> FILE* stores the pointer given by the fopen() function which is pointer to a structure in 
   memory managed by the C Standard Library.
   -> That pointer Represents a file stream.
   -> It contains all info about the file.
   -> It is an abstraction used to manage file I/O operations.
   */

    if (!file) {     // to check file exists
         

       
        printf("Error: Unable to open file for saving.\n");
        return;
    }


     /* 
   -> fprintf() is a standard library function in C used to write formatted data to a specific file stream.
   -> It works like printf(), but instead of printing to the console, it writes to a file.
   -> format: The format string that specifies how the output should be 
   formatted (e.g., %d for integers, %s for strings).
   */

    // writing to a specified file

    fprintf(file, "Allocated Ranges: %d\n", allocated_count);
    for (int i = 0; i < allocated_count; i++) {
        fprintf(file, "%d %d\n", allocated[i][0], allocated[i][1]);
    }

    fprintf(file, "Unallocated Ranges: %d\n", unallocated_count);
    for (int i = 0; i < unallocated_count; i++) {
        fprintf(file, "%d %d\n", unallocated[i][0], unallocated[i][1]);
    }


// here as I am writing the data to text file the data types will chnage in string form.
   
/* FOR FCLOSE()
-> Purpose: Closes an opened file and releases associated resources.
-> Flushes Buffers: Ensures all written data is saved to the file.
-> Prevents Leaks: Frees file descriptors to avoid resource exhaustion. Failing to close files after 
use can lead to resource leaks, as the file descriptors may remain in use, potentially causing your 
program or system to run out of file handles.
-> Most operating systems limit the number of files a program can open simultaneously. If this limit is 
reached, new files cannot be opened.
-> Invalidates Pointer: The FILE* becomes unusable after closing.
*/

    fclose(file);
    printf("Memory state saved to %s.\n", filename);
}



/*
-> creating a function for loading the previously saved state
*/

void load_state(const char *filename) {

    // reading the file by specifying the read mode

    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Error: Unable to open file for loading.\n");
        return;
    }

    /*
-> The fscanf() function is used to read formatted input from a file. It works similarly to scanf(), but 
instead of reading from standard input (keyboard), it reads data from a file specified by a FILE* pointer.
-> here the fscanf() is reading a allocated count from the file and storing it into the original 
allocated_count variable.
-> while for loop is reading the range values from the file to load the previous saved state.
-> same with the unallocated_count variable.
*/


    fscanf(file, "Allocated Ranges: %d\n", &allocated_count);
    for (int i = 0; i < allocated_count; i++) {
        fscanf(file, "%d %d\n", &allocated[i][0], &allocated[i][1]);
    }

    fscanf(file, "Unallocated Ranges: %d\n", &unallocated_count);
    for (int i = 0; i < unallocated_count; i++) {
        fscanf(file, "%d %d\n", &unallocated[i][0], &unallocated[i][1]);
    }

    fclose(file);
    printf("Memory state loaded from %s.\n", filename);
    print_map();
}


/*
-> function to print the ranges in the table format
*/
void print_table(const char *label, int ranges[MAX_RANGE][2], int count) {



    /*
    -> Efficient Memory Usage: Passing a pointer (const char *) to a string is memory-efficient
     because only the address of the string is passed, not the entire string.
    -> Standard Practice for Strings: In C, strings are arrays of characters, and using a 
    pointer (const char *) is the standard and preferred way to pass strings to functions.
    -> The const keyword ensures that the string pointed to by label cannot be modified inside 
    the function. This helps avoid accidental changes to the string, ensuring that the function only
    reads the string.
    -> range[MAX_RANGE][2] is the definition of a 2D array in C. It declares an array named ranges with
    MAX_RANGES rows and 2 columns. Each row represents a range with a start and end value, and each
    column holds one of the values (start or end).
    */


    printf("\n%s:\n", label);
    printf("+-----------+------------+------------+\n");
    printf("|   SI      |   Start    |    End     |\n");
    printf("+-----------+------------+------------+\n");
    for (int i = 0; i < count; i++) {
        printf("| %-9d | %-10d | %-10d |\n", i, ranges[i][0], ranges[i][1]);
    }
    printf("+-----------+------------+------------+\n");


     /* 
    -> %-9d is the string formatter, numericals are getting printed in the integer form, whatever 
    spaces are remaining in 9 characters are gets printed empty here.
    -> same logic works for the other formatter.
    -> also the dasg denotes the left alignment.
    */

}



/*
-> Function to print the current memory map
*/
void print_map() {
    print_table("Allocated Memory", allocated, allocated_count);
    print_table("Unallocated Memory", unallocated, unallocated_count);
}


/*
-> main function
*/
int main() {
    // First, call the initialize memory function
    initialize_memory();

    char input[100];   // To store the entire input line
    char command[50];  // To store the main command

    // Infinite loop to process user commands
    while (1) {
        printf("\nEnter a command (alloc <block_size>, free <start_address> <size>, print_map, compact, save <file.txt>, load <file.txt>, exit): ");
        

         /* 
        -> The strcmp function in C is used to compare two 
        strings lexicographically (character by character). It is part of the string.h library.
        -> 0: If both strings are equal (i.e., str1 == str2).
        -> <0: If str1 is lexicographically less than str2 (i.e., str1 comes before str2 in dictionary order).
        -> >0: If str1 is lexicographically greater than str2 (i.e., str1 comes after str2 in dictionary order).        
        */


        // Read the entire input as a string
        /*
        -> The fgets function in my program is used to read an entire line of input from the user 
        and store it into the input array
        */
        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("Error reading input. Please try again.\n");
            continue;
        }


        //The fgets function in my program is used to read an entire line of input from the user and store it into the input array

        // Remove the newline character from the input
        input[strcspn(input, "\n")] = '\0';

        // Parse the main command from the input
        sscanf(input, "%s", command);

        // Handle the "alloc" command
        if (strcmp(command, "alloc") == 0) {
            int size;
            if (sscanf(input, "alloc %d", &size) == 1 && size > 0) {
                allocate_memory(size);
            } else {
                printf("Error: Invalid syntax. Usage: alloc <block_size>\n");
            }
        }
        // Handle the "free" command
        else if (strcmp(command, "free") == 0) {
            int start, size;
            if (sscanf(input, "free %d %d", &start, &size) == 2 && start >= 0 && size > 0) {
                free_memory(start, size);
            } else {
                printf("Error: Invalid syntax. Usage: free <start_address> <size>\n");
            }
        }
        // Handle the "print_map" command
        else if (strcmp(command, "print_map") == 0) {
            if (strcmp(input, "print_map") == 0) {
                print_map();
            } else {
                printf("Error: Invalid syntax. Usage: print_map\n");
            }
        }
        // Handle the "compact" command
        else if (strcmp(command, "compact") == 0) {
            if (strcmp(input, "compact") == 0) {
                compact();
            } else {
                printf("Error: Invalid syntax. Usage: compact\n");
            }
        }
        // Handle the "save" command
        else if (strcmp(command, "save") == 0) {
            char filename[50];
            if (sscanf(input, "save %s", filename) == 1 && strstr(filename, ".txt") == (filename + strlen(filename) - 4)) {
                save_state(filename);
            } else {
                printf("Error: Invalid syntax. Usage: save <file.txt>\n");
            }
        }
        // Handle the "load" command
        else if (strcmp(command, "load") == 0) {
            char filename[50];
            if (sscanf(input, "load %s", filename) == 1 && strstr(filename, ".txt") == (filename + strlen(filename) - 4)) {
                load_state(filename);
            } else {
                printf("Error: Invalid syntax. Usage: load <file.txt>\n");
            }
        }
        // Handle the "exit" command
        else if (strcmp(command, "exit") == 0) {
            if (strcmp(input, "exit") == 0) {
                break;
            } else {
                printf("Error: Invalid syntax. Usage: exit\n");
            }
        }
        // Handle invalid commands
        else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}