#include "defaults.h"
#include <stdlib.h>
#include <unistd.h>
#include <dirent.h>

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



void set_app_envirements(){
	if ( ROOT_DIR.str || ROOT_DIR.len > 0) {
	return;
	}

	ROOT_DIR.str = calloc(1, Kib(1));
	ROOT_DIR. len = readlink("/proc/self/exe", ROOT_DIR.str, 199);

}
