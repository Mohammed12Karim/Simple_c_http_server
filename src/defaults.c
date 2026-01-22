#include "defaults.h"
#include <stdlib.h>

string *create_string(char *str, u64 len) {
  if (!str || len <= 0) {
    return NULL;
  }
  string *s = calloc(1, len);
  s->str = str;
  s->len = len;

  return s;
}

void clean_string(string s) {
  if (!s.str) {
    return;
  }
  free(s.str);
  s.len = 0;
  s.str = NULL;
}
