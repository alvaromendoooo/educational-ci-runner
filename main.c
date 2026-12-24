#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKEN 128
#define MAX_OUT 256
#define MAX_TOTAL 4096

char *parse_result(const char *resource, 
                   char *out, size_t out_size,
                   const char *value,
                   char *result, size_t result_size);
void delete_char(char *string, char remove);
static void strip_newlines(char *s);

int main(void) {
    char line[1024];
    char total[MAX_TOTAL] = "";
    size_t total_len = 0;
    int first = 1;

    while (fgets(line, sizeof line, stdin)) {
        if (line[0] == '\n' || line[0] == 0) continue;
        // Separate resources and values from input lines
        char *delimiter = strchr(line, ':');
        if (!delimiter)
        {
          printf("Invalid format: need a space between resource name and its value\n");
          return 1;
        }

        *delimiter = '\0';
        char resource[MAX_TOKEN];
        snprintf(resource, sizeof(resource), "%s", line);
        
        // Get the value of the resource
        char *value = delimiter + 1;
        while (*value == ' ' || *value == '\t') value++;
        strip_newlines(value);

        char normalized[MAX_TOKEN];
        char formatted[MAX_OUT];
        char *res = parse_result(resource, normalized, sizeof(normalized), 
                                 value, formatted, sizeof(formatted));
        
        if (res && total_len + 1 < sizeof(total))
        {
          const char *sep = "";
          if (!first)
          {
            if (strncmp(res, "ON ", 3) == 0)
            {
              sep = " ";
            } else 
            {
              sep = "\n  ";
            }
          }
          int written = snprintf(total + total_len, sizeof(total) - total_len, "%s%s", sep, res);
          if (written > 0) 
          {
            size_t w = (size_t)written;
            total_len += (w < sizeof(total) - total_len) ? w : (sizeof(total) - total_len - 1);
          }
          first = 0;
        }
    }
    if (!first)
    {
      printf("%s\n", total);
    }
    return 0;
}

static void strip_newlines(char *s)
{
  if (!s) return;
  s[strcspn(s, "\r\n")] = '\0';
}

void delete_char(char *string, char remove)
{
  size_t lect = 0;
  size_t escr = 0;

  while(string[lect] != '\0')
  {
    if (string[lect] != remove)
    {
      string[escr++] = string[lect];
    }
    lect++;
  }

  string[escr] = '\0';
}

char *parse_result(const char *resource, 
                   char *out, size_t out_size, 
                   const char *value,
                   char *result, size_t result_size)
{
  if (!out || out_size == 0 || !result || result_size == 0) return NULL;
  if (!resource) 
  {
    out[0] = '\0';
    return out;
  } else 
  {
    snprintf(out, out_size, "%s", resource);
    delete_char(out, ':');

    for (size_t i = 0; out[i] != '\0'; i++)
    {
      out[i] = (char)toupper((unsigned char)out[i]);
    }
  }
  
  const char *val = value ? value : "";

  if (strcmp(out, "JOB") == 0)
  {
    snprintf(result, result_size, "%s %s", out, val);
  } else if (strcmp(out, "RUNS-ON") == 0) 
  {
    snprintf(result, result_size, "ON %s", val);
  } else if (strcmp(out, "- RUN") == 0) 
  {
    snprintf(result, result_size, "STEP RUN %s", val);
  } else if (strcmp(out, "- USES") == 0) 
  {
    snprintf(result, result_size, "STEP USES %s", val);
  } else 
  {
    snprintf(result, result_size, "UNKNOWN %s", val);
  }

  return result;
}
