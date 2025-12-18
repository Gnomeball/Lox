#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "chunk.h"
#include "common.h"
#include "debug.h"
#include "vm.h"

static void repl(void) {
  char line[1024];
  for (;;) {
    printf("> ");

    if (!fgets(line, sizeof(line), stdin)) {
      printf("\n");
      break;
    }

    // If we capture this, we can setup an echo to return last status
    interpret(line);
  }
}

static char *read_file(const char *path) {
  // Open the file for reading
  FILE *file = fopen(path, "rb");

  // If we can't open the file for reading
  if (NULL == file) {
    fprintf(stderr, "Could not open file \"%s\"", path);
    exit(ENOENT);
  }

  // Get the length of the file
  fseek(file, 0L, SEEK_END);
  size_t file_size = ftell(file);
  rewind(file);

  // Allocate a buffer for the file content
  char *buffer = (char *)malloc(file_size + 1);

  // If we can't find enough space (unlikely)
  if (NULL == buffer) {
    fprintf(stderr, "Not enough memory to read \"%s\"", path);
    exit(ENOSPC);
  }

  // Copy contents into buffer
  size_t bytes_read = fread(buffer, sizeof(char), file_size, file);

  // If the read fails (extremely unlikely)
  if (file_size > bytes_read) {
    fprintf(stderr, "Could not read file \"%s\"", path);
    exit(EACCES);
  }

  // Make the string safe
  buffer[bytes_read] = '\0';

  // Close the file
  fclose(file);
  return buffer;
}

static void run_file(const char *path) {
  char *source = read_file(path);
  InterpretResult result = interpret(source);
  free(source);

  if (INTERPRET_COMPILE_ERROR == result) {
    fprintf(stderr, "Error during compilation of file \"%s\"", path);
    (exit(5));
  }
  if (INTERPRET_RUNTIME_ERROR == result) {
    fprintf(stderr, "Error during execution of file \"%s\"", path);
    (exit(5));
  }
}

int main(int argc, const char *argv[]) {
  init_VM();

  if (1 == argc) {
    repl();
  } else if (2 == argc) {
    run_file(argv[1]);
  } else {
    fprintf(stderr, "Usage: lox [path]\n");
    exit(E2BIG);
  }

  free_VM();
  return 0;
}
