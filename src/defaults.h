#ifndef SERVER_DEFAULTS_H
#define SERVER_DEFAULTS_H

#define Min(x, y) (x < y) ? x : y
#define Max(x, y) (x > y) ? x : y

#define Kib(x) (u64) x << 10
#define Mib(x) (u64) x << 20
#define Gib(x) (u64) x << 30

#define STR_HELPER(x) #x
#define STR(x) STR_HELPER(x)

#include <stdint.h>

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

typedef struct string {
  u64 len;
  char *str;
} string;

string *create_string(char *str, u64 len);
void clean_string(string);

string ROOT_DIR;

void set_app_envirements();

// string SERVER_MAIN_DIR;

#endif
