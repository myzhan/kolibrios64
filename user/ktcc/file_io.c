#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define READ_MAX 255

/* Use exclusive creation so cleanup never removes an existing file. */
static char names[2][FILENAME_MAX];
static int created[2];
static uint64_t FILE_SIZE = 128 * 1024 + 513;

static void remove_generated_files(void)
{
    for (int i = 0; i < 2; i++)
        if (created[i]) remove(names[i]);
}

int base_io_test()
{
    static char test_str1[] = "123454567890abcdefghijklmnopqrstufvwxyz";
    static char test_str2[READ_MAX];

    const char *filename = names[0];

    int i = 0;
    FILE* f;

    // write to file
    debug_printf("Write file...\n");
    f = fopen(filename, "wx");
    if (!f) return 1;
    created[0] = 1;

    while (test_str1[i] != 'a') {
        if (fputc(test_str1[i], f) == EOF) { fclose(f); return 1; }
        i++;
    }
    fclose(f);

    // append to file
    debug_printf("Append file...\n");
    f = fopen(filename, "a");
    if (!f) return 1;
    fputs(test_str1 + i, f);
    char null_term = '\0';
    fwrite(&null_term, sizeof(char), 1, f);
    if (ferror(f)) { fclose(f); return 1; }
    fclose(f);

    debug_printf("Read file...\n");
    f = fopen(filename, "r");
    if (!f) return 1;
    i = 0;
    int c;
    while (i < READ_MAX && (c = fgetc(f)) != EOF) {
        test_str2[i++] = c;
        if (c) fputc(c, stdout);
    }
    int ok = feof(f) && !ferror(f) && i == sizeof(test_str1)
             && !memcmp(test_str2, test_str1, sizeof(test_str1));
    fclose(f);
    printf("\n%s\n", test_str1);
    puts(ok ? "TEST: OK!" : "TEST: FAIL!");
    return !ok;
}

int big_file_test(void)
{
    const char *FILE_NAME = names[1];
    const size_t BUFFER_SIZE = 65536;
    FILE* file = NULL;
    uint8_t* buffer = NULL;
    uint64_t bytes_written = 0;

    char test_string[] = "LIBC_LARGE_FILE_TEST_PASSED";
    char read_string[sizeof(test_string)] = { 0 };

    printf("=== Starting libc Block I/O Test ===\n");
    printf("Target file size: %.2f GiB (%llu bytes)\n", (double)FILE_SIZE / (1024 * 1024 * 1024), (unsigned long long)FILE_SIZE);

    // 1. Allocate memory for the write buffer
    buffer = malloc(BUFFER_SIZE);
    if (!buffer) {
        fprintf(stderr, "Error allocating memory for buffer\n");
        return 1;
    }
    memset(buffer, 0xAA, BUFFER_SIZE); // Fill buffer with a dummy pattern

    // 2. Create and fill the file
    file = fopen(FILE_NAME, "wb+x");
    if (file) created[1] = 1;
    if (!file) {
        fprintf(stderr, "Error creating file\n");
        free(buffer);
        return 1;
    }

    puts("Writing blocks...");
    fflush(stdout);

    while (bytes_written < FILE_SIZE) {
        size_t want = min(FILE_SIZE - bytes_written, BUFFER_SIZE);
        size_t count = fwrite(buffer, 1, want, file);
        if (count != want) {
            fprintf(stderr, "\nError during block write\n");
            fclose(file);
            free(buffer);
            return 1;
        }
        bytes_written += count;
        printf("\r %lu/%lu", (unsigned long)bytes_written, (unsigned long)FILE_SIZE);
    }

    printf("\nDone.\n");
    free(buffer); // Buffer is no longer needed

    // 3. Testing 64-bit positioning
    printf("Seeking to 100 bytes before the end... ");

    // Fallback for POSIX/C11 environments without fseeko
    fpos_t pos;
    pos = FILE_SIZE - 100;
    if (fsetpos(file, &pos) != 0) {
        fprintf(stderr, "Error executing fsetpos\n");
        fclose(file);
        return 1;
    }
    printf("Done.\n");

    // 4. Write a verification string near the end of the large file
    printf("Writing verification tag... ");
    if (fwrite(test_string, 1, strlen(test_string), file) != strlen(test_string)) {
        fprintf(stderr, "Error writing tag\n");
        fclose(file);
        return 1;
    }
    printf("Done.\n");

    // 5. Reset buffers and read back the verification tag
    printf("Flushing streams and reading the tag back... ");
    fflush(file);

    if (fsetpos(file, &pos) != 0) {
        fprintf(stderr, "Error executing fsetpos before read\n");
        fclose(file);
        return 1;
    }

    if (fread(read_string, 1, strlen(test_string), file) != strlen(test_string)) {
        fprintf(stderr, "Error reading tag\n");
        fclose(file);
        return 1;
    }

    fclose(file);

    printf("\nRead string: %s\n", read_string);
    if (strcmp(test_string, read_string) == 0) {
        printf("=== TEST SUCCESSFUL! block and position checks passed ===\n");
        return 0;
    }

    printf("=== TEST FAILED! Data corruption or offset mismatch ===\n");
    return 1;
}

typedef int (*func_t)();

const static func_t tests_list[] = {
    base_io_test,
    big_file_test
};

int main(int argc, char** argv)
{
    const char *dir = argc > 1 ? argv[1] : "/";
    if (argc > 3 || (argc == 3 && strcmp(argv[2], "--5g"))) return 2;
    if (argc == 3) FILE_SIZE = 5ULL * 1024 * 1024 * 1024;
    const char *sep = *dir && dir[strlen(dir)-1] == '/' ? "" : "/";
    for (int i = 0; i < 2; i++) {
        int n = snprintf(names[i], FILENAME_MAX, "%s%s%s", dir, sep,
                         i ? "large_test_file.bin" : "testfile.txt");
        if (!*dir || n < 0 || n >= FILENAME_MAX) return 2;
    }
    if (atexit(remove_generated_files)) return 1;

    for (size_t i = 0; i < sizeof(tests_list) / sizeof(*tests_list); i++) {
        if (tests_list[i]()) {
            printf("Fail test #%lu\n", i + 1);
            return 1;
        }
    }

    return 0;
}
