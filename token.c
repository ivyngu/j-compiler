#include "token.h"

bool next_token(FILE *j_file, token *output)
{
  char input[500];
  int num_read = fscanf(j_file, "%s", input);
  while (num_read != EOF) {
  while (strchr(input, ';') != NULL)
  {

     char c;
    do {
      c = fgetc(j_file);
    } while (c != '\n');
    fscanf(j_file, "%s", input);
  }
  if (!strcmp(input, "-"))
  {
    output->type = MINUS;
  }
  else if (isdigit(input[0]) || (input[0] == '-'))
  {
    output->type = LITERAL;
    int value;
    if (strstr(input, "0x"))
    {
      sscanf(input, "%X", &value);
    }
    else
    {
      sscanf(input, "%d", &value);
    }
    output->literal_value = value;
  }
  else if (!strcmp(input, "defun"))
  {
    output->type = DEFUN;
  }
  else if (!strcmp(input, "return"))
  {
    output->type = RETURN;
  }
  else if (!strcmp(input, "+"))
  {
    output->type = PLUS;
  }
  else if (!strcmp(input, "*"))
  {
    output->type = MUL;
  }
  else if (!strcmp(input, "/"))
  {
    output->type = DIV;
  }
  else if (!strcmp(input, "%"))
  {
    output->type = MOD;
  }
  else if (!strcmp(input, "if"))
  {
    output->type = IF;
  }
  else if (!strcmp(input, "else"))
  {
    output->type = ELSE;
  }
  else if (!strcmp(input, "endif"))
  {
    output->type = ENDIF;
  }
  else if (!strcmp(input, "while"))
  {
    output->type = WHILE;
  }
  else if (!strcmp(input, "endwhile"))
  {
    output->type = ENDWHILE;
  }
  else if (!strcmp(input, "lt"))
  {
    output->type = LT;
  }
  else if (!strcmp(input, "le"))
  {
    output->type = LE;
  }
  else if (!strcmp(input, "eq"))
  {
    output->type = EQ;
  }
  else if (!strcmp(input, "ge"))
  {
    output->type = GE;
  }
  else if (!strcmp(input, "gt"))
  {
    output->type = GT;
  }
  else if (!strcmp(input, "and"))
  {
    output->type = AND;
  }
  else if (!strcmp(input, "or"))
  {
    output->type = OR;
  }
  else if (!strcmp(input, "not"))
  {
    output->type = NOT;
  }
  else if (!strcmp(input, "drop"))
  {
    output->type = DROP;
  }
  else if (!strcmp(input, "dup"))
  {
    output->type = DUP;
  }
  else if (!strcmp(input, "swap"))
  {
    output->type = SWAP;
  }
  else if (!strcmp(input, "rot"))
  {
    output->type = ROT;
  }
  else if (strstr(input, "arg"))
  {
    output->type = ARG;
    output->arg_no = input[3] - '0';
  }
  else if (isalpha(input[0]) && isalpha(input[1]))
  {
    output->type = IDENT;
    for (int i = 0; i < 250; i++)
    {
      output->str[i] = input[i];
    }
  }
  else
  {
    output->type = BAD_TOKEN;
  }
  return true;
  }
  return false;
}