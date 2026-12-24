#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 7
#define MAX_TOKEN 10

static int order_rank(const char *name, const char *const order[], size_t order_len);
void sort_orders(const char *const order[], size_t order_len, 
                 char current[][MAX_TOKEN], size_t n_items);

int main(void) {
    const char *order[] = {
      "setup",
      "lint",
      "build",
      "test",
      "security",
      "artifact",
      "deploy"
    };
    const size_t order_len = sizeof(order) / sizeof(order[0]);

    char line[1024];
    int has_line = 0;
    while (fgets(line, sizeof line, stdin)) {
        if (line[0] == '\n' || line[0] == 0) continue;
        has_line = 1;
        break;
    }
    
    if(!has_line) return 0;

    // Delete special characters at end of line, if exists
    line[strcspn(line, "\r\n")] = '\0';
    
    // Separate command name and list of string
    char *delimiter = strchr(line, ' ');
    if (!delimiter)
    {
      printf("Invalid format: need a space\n");
      return 1;
    }
    
    // Now line contains command name
    *delimiter = '\0';
    char command[MAX_TOKEN];
    snprintf(command, sizeof(command), "%s", line);

    // Get the list of strings
    char *list = delimiter + 1;
    while (*list == ' ') list++; // In case there is more than ONE space between command and list
  
    // Get the list of strings as a vector of it
    char items[MAX_ITEMS][MAX_TOKEN];
    int n_items = 0;

    char *token = strtok(list, ",");
    while (token != NULL && n_items < MAX_ITEMS)
    {
      while (*token == ' ') token++; // Clean white spaces after comas
      snprintf(items[n_items], sizeof(items[n_items]), "%s", token);
      n_items++;
      token = strtok(NULL, ",");
    }

    sort_orders(order, order_len, items, n_items);
    for (size_t i = 0; i < n_items; i++)
    {
      printf("%s%s", items[i], (i + 1 < n_items) ? "," : "\n");
    }
    return 0;
}

static int order_rank(const char *name, const char *const order[], size_t order_len)
{
  // Indicates the order of items in list
  for (size_t i = 0; i < order_len; i++)
  {
    if (strcmp(name, order[i]) == 0)
    {
      return (int)i;
    }
  }
  // Unknown ones goes to the last
  return (int)order_len;
}

void sort_orders(const char *const order[], size_t order_len,
                char current[][MAX_TOKEN], size_t n_items)
{
  char temp[MAX_TOKEN];

  for (size_t i = 0; i < n_items; i++)
  {
    for (size_t j = i + 1; j < n_items; j++)
    {
      if (order_rank(current[j], order, order_len) < 
          order_rank(current[i], order, order_len))
      {
        snprintf(temp, sizeof(temp), "%s", current[i]);
        snprintf(current[i], sizeof(current[i]), "%s", current[j]);
        snprintf(current[j], sizeof(current[j]), "%s", temp);
      }
    }
  }
}
