#include "translate.h"

int value = 0;
bool isElse = false;

void prologue(FILE *out_file, token ident) {
  fprintf(out_file, "%s\n", ".CODE");
  fprintf(out_file, "%s\n", ".FALIGN");
  fprintf(out_file, "%s\n", ident.str);
  fprintf(out_file, "%s\n", "STR R7, R6, #-2");
  fprintf(out_file, "%s\n", "STR R5, R6, #-3");
  fprintf(out_file, "%s\n", "ADD R6, R6, #-3");
  fprintf(out_file, "%s\n", "ADD R5, R6, #0");
}

void epilogue(FILE *out_file) {
  fprintf(out_file, "%s\n", "LDR R7, R6, #0");
  fprintf(out_file, "%s\n", "ADD R6, R5, #0");
  fprintf(out_file, "%s\n", "ADD R6, R6, #3");
  fprintf(out_file, "%s\n", "STR R7, R6, #-1");
  fprintf(out_file, "%s\n", "LDR R5, R6, #-3");
  fprintf(out_file, "%s\n", "LDR R7, R6, #-2");
  fprintf(out_file, "%s\n", "RET");
}

void add_literal(FILE *out_file, token input) {
  if (input.literal_value <= 255 && input.literal_value >= -256) {
    fprintf(out_file, "%s", "CONST R0, #");
    fprintf(out_file, "%d\n", input.literal_value);
  } else {
    fprintf(out_file, "%s", "CONST R0, #");
    fprintf(out_file, "%d\n", ((input.literal_value) & 0xFF));
    fprintf(out_file, "%s", "HICONST R0, #");
    fprintf(out_file, "%d\n", ((input.literal_value) & 0xFF00) >> 8);
  }
  fprintf(out_file, "%s\n", "ADD R6, R6, #-1");
  fprintf(out_file, "%s\n", "STR R0, R6, #0");
}

void body(FILE *out_file, FILE *in_file, token input) {
  if (input.type == PLUS) {
    arithmetic(out_file, "ADD");
  } else if (input.type == MINUS) {
    arithmetic(out_file, "SUB");
  } else if (input.type == MUL) {
    arithmetic(out_file, "MUL");
  } else if (input.type == DIV) {
    arithmetic(out_file, "DIV");
  } else if (input.type == MOD) {
    arithmetic(out_file, "MOD");
  } else if (input.type == AND) {
    arithmetic(out_file, "AND");
  } else if (input.type == OR) {
    arithmetic(out_file, "OR");
  } else if (input.type == NOT) {
    fprintf(out_file, "%s\n", "LDR R0, R6, #0");
    fprintf(out_file, "%s", "NOT");
    fprintf(out_file, " ");
    fprintf(out_file, "%s", "R0, ");
    fprintf(out_file, "%s\n", "R0");
    fprintf(out_file, "%s\n", "STR R0, R6, #0");
  } else if (input.type == DROP) {
    fprintf(out_file, "%s\n", "ADD R6, R6, #1");
  } else if (input.type == DUP) {
    fprintf(out_file, "%s\n", "ADD R6, R6, #-1");
    fprintf(out_file, "%s\n", "LDR R0, R6, #1");
    fprintf(out_file, "%s\n", "STR R0, R6, #0");
  } else if (input.type == SWAP) {
    fprintf(out_file, "%s\n", "LDR R0, R6, #1");
    fprintf(out_file, "%s\n", "LDR R1, R6, #0");
    fprintf(out_file, "%s\n", "STR R0, R6, #0");
    fprintf(out_file, "%s\n", "STR R1, R6, #1");
  } else if (input.type == ROT) {
    fprintf(out_file, "%s\n", "LDR R0, R6, #2");
    fprintf(out_file, "%s\n", "LDR R1, R6, #1");
    fprintf(out_file, "%s\n", "LDR R2, R6, #0");
    fprintf(out_file, "%s\n", "STR R0, R6, #0");
    fprintf(out_file, "%s\n", "STR R2, R6, #1");
    fprintf(out_file, "%s\n", "STR R1, R6, #2");
  } else if (input.type == LT || input.type == LE || input.type == EQ 
  || input.type == GE || input.type == GT) {
    compare(out_file, input);
  } else if (input.type == ARG) {
    arg(out_file, input.arg_no);
  } else if (input.type == LITERAL) {
    add_literal(out_file, input);
  } else if (input.type == IDENT) {
    fprintf(out_file, "%s", "JSR ");
    fprintf(out_file, "%s\n", input.str);
    fprintf(out_file, "%s\n", "LDR R7, R6, #-1");
    fprintf(out_file, "%s\n", "ADD R6, R6, #-1");
  } else if (input.type == IF) {
    ifBody(out_file, in_file, input);
  } else if (input.type == WHILE) {
    whileBody(out_file, in_file, input);
  }
}

void ifBody(FILE *out_file, FILE *in_file, token input) {
  int index = value++;
  if (input.type == IF) {
    fprintf(out_file, "%s\n", "ADD R6, R6, #1");
    fprintf(out_file, "%s\n", "LDR R0, R6, #-1");
    fprintf(out_file, "%s", "BRz ELSE_");
    fprintf(out_file, "%d\n", index);
  }
  next_token(in_file, &input);
  while (input.type != ELSE && input.type != ENDIF) {
    body(out_file, in_file, input);
    next_token(in_file, &input);
  }
  if (input.type == ELSE) {
    isElse = true;
    fprintf(out_file, "%s", "JMP ENDIF_");
    fprintf(out_file, "%d\n", index);
    fprintf(out_file, "%s", "ELSE_");
    fprintf(out_file, "%d\n", index);
    next_token(in_file, &input);
    while (input.type != ENDIF) {
      body(out_file, in_file, input);
      next_token(in_file, &input);
    }
  }
  if (input.type == ENDIF) {
    if (!isElse) {
      fprintf(out_file, "%s", "ELSE_");
      fprintf(out_file, "%d\n", index);
      isElse = false;
    }
    fprintf(out_file, "%s", "ENDIF_");
    fprintf(out_file, "%d\n", index);
  }
}

void whileBody(FILE *out_file, FILE *in_file, token input) {
  int index = value++;
  if (input.type == WHILE) {
    fprintf(out_file, "%s\n", "ADD R6, R6, #1");
    fprintf(out_file, "%s\n", "LDR R0, R6, #-1");
    fprintf(out_file, "%s", "BRz ENDWHILE_");
    fprintf(out_file, "%d\n", index);
    fprintf(out_file, "%s", "WHILE_");
    fprintf(out_file, "%d\n", index);
  }
  next_token(in_file, &input);
  while (input.type != ENDWHILE) {
    body(out_file, in_file, input);
    next_token(in_file, &input);
  }
  if (input.type == ENDWHILE) {
    fprintf(out_file, "%s\n", "ADD R6, R6, #1");
    fprintf(out_file, "%s\n", "LDR R0, R6, #-1");
    fprintf(out_file, "%s", "BRnp WHILE_");
    fprintf(out_file, "%d\n", index);
    fprintf(out_file, "%s", "ENDWHILE_");
    fprintf(out_file, "%d\n", index);
  }
}

void popTwoOffStack(FILE *out_file) {
  fprintf(out_file, "%s\n", "LDR R0, R6, #0");
  fprintf(out_file, "%s\n", "LDR R1, R6, #1");
}

void arithmetic(FILE *out_file, char* type) {
  popTwoOffStack(out_file);
  fprintf(out_file, "%s", type);
  fprintf(out_file, " ");
  fprintf(out_file, "%s", "R0");
  fprintf(out_file, ", ");
  fprintf(out_file, "%s", "R0");
  fprintf(out_file, ", ");
  fprintf(out_file, "%s\n", "R1");
  fprintf(out_file, "%s\n", "ADD R6, R6, #1");
  fprintf(out_file, "%s\n", "STR R0, R6, #0");
}

void compare(FILE *out_file, token input) {
  int index = value++;
  popTwoOffStack(out_file);
  fprintf(out_file, "%s\n", "CMP R0, R1");
  if (input.type == LT) {
    fprintf(out_file, "%s", "BRn CHANGE_");
    fprintf(out_file, "%d\n", index);
  } else if (input.type == LE) {
    fprintf(out_file, "%s", "BRnz CHANGE_");
    fprintf(out_file, "%d\n", index);
  } else if (input.type == EQ) {
    fprintf(out_file, "%s", "BRz CHANGE_");
    fprintf(out_file, "%d\n", index);
  } else if (input.type == GE) {
    fprintf(out_file, "%s", "BRzp CHANGE_");
    fprintf(out_file, "%d\n", index);
  } else if (input.type == GT) {
    fprintf(out_file, "%s", "BRp CHANGE_");    
    fprintf(out_file, "%d\n", index);
  }
  fprintf(out_file, "%s\n", "CONST R0, #0");
  fprintf(out_file, "%s\n", "ADD R6, R6, #1");
  fprintf(out_file, "%s\n", "STR R0, R6, #0");
  fprintf(out_file, "%s", "JMP AFTER_");
  fprintf(out_file, "%d\n", index);
  fprintf(out_file, "%s", "CHANGE_");
  fprintf(out_file, "%d\n", index);
  fprintf(out_file, "%s\n", "CONST R0, #1");
  fprintf(out_file, "%s\n", "ADD R6, R6, #1");
  fprintf(out_file, "%s\n", "STR R0, R6, #0");
  fprintf(out_file, "%s", "AFTER_");
  fprintf(out_file, "%d\n", index);
}

void arg(FILE *out_file, int arg) {
  fprintf(out_file, "%s\n", "ADD R6, R6, #-1");
  fprintf(out_file, "%s", "LDR R2, R5, #");
  fprintf(out_file, "%d\n", arg + 2);
  fprintf(out_file, "%s\n", "STR R2, R6, #0");
}