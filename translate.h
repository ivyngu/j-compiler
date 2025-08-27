#ifndef TRANSLATE_H
#define TRANSLATE_H

#include "token.h"
#include "translate.h"

void prologue(FILE *out_file, token ident); 

void epilogue(FILE *out_file);

void add_literal(FILE *out_file, token input);

void body(FILE *out_file, FILE *in_file, token input);

void popTwoOffStack(FILE *out_file);

void arithmetic(FILE *out_file, char* type);

void compare(FILE *out_file, token input);

void arg(FILE *out_file, int arg);

void ifBody(FILE *out_file, FILE *in_file, token input);

void whileBody(FILE *out_file, FILE *in_file, token input);

#endif  // TRANSLATE_H