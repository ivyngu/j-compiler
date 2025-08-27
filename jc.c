#include "token.h"
#include "translate.h"
#include <string.h>


int main(int argc, char* argv[]) {
  FILE* in_file = fopen(argv[1], "r");
  char* name = argv[1];
  int len = strlen(name);
  name[len - 1] = 'a';
  name = strcat(name, "sm\0");
  FILE *out_file = fopen(name, "w");
  if (in_file == NULL) {
      return 0;
  }
  if (out_file == NULL) {
    return 0;
  }
  token curr_token;
  while (next_token(in_file, &curr_token)) {
    if (curr_token.type == DEFUN) {
      next_token(in_file, &curr_token);
      prologue(out_file, curr_token);
      next_token(in_file, &curr_token);
      while (curr_token.type != RETURN) {
        body(out_file, in_file, curr_token);
        next_token(in_file, &curr_token);
      }
      epilogue(out_file);
    } else {
      body(out_file, in_file, curr_token);
    }
  }
  fclose(in_file);
  fclose(out_file);
}
