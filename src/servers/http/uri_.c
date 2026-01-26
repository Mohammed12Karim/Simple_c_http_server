#include "uri_.h"

#include <stdlib.h>
#include <string.h>

void clean_uri(URI uri) {
  free(uri.uri.str);
  uri.uri.len = 0;
}

int8_t uri_check(URI *uri);

int8_t compare_uri(URI *uri1, URI *uri2) {
  // TODO: change this simple comparasion to a one that accuallly work
	/*
	 * most likely slice to strings into tokens of /tocke/tok2/... then compare each token
	*/
  int min = Min(uri1->uri.len, uri2->uri.len);
  if (strncmp(uri1->uri.str, uri2->uri.str, min) != 0) {
    return -1;
  }
  return 0;
}
