#include "views.h"
#include <asm-generic/errno-base.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>

/*
 * Private Declarations:
 */

static int open_failed(string file_name, int err);

/*
 * Public Definitions:
 */

Response_Result *open_html(string file_name) {
  Response_Result *res = malloc(sizeof(Response_Result));
  if (!res) {
    return NULL;
  }
  res->err = 0;
  res->response = NULL;
  if (!file_name.str || file_name.len <= 0) {
    res->err = 1;
    return res;
  }
  FILE *html = fopen(file_name.str, "r");
  if (!html) {
    int err = errno;
    open_failed(file_name, err);
  }

  return res;
}

/*
 * Private Definitions:
 */

static int open_failed(string file_name, int err) {
  switch (err) {
  case EINVAL:
    break;
  }
}
