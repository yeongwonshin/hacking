#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>

#define MAX_ITEMS 16
#define MAX_NAME_LEN 40

typedef struct item {
  char name[MAX_NAME_LEN];
  void (*print_info)(struct item *i);
  int descr_len;
  char *descr_buf;
} item;

item *items[MAX_ITEMS];

/* Your goal is to execute this function with "secret.txt" as argument. */
void run_cat(char *filepath) {
  char *argv[3];
  argv[0] = "/bin/cat";
  argv[1] = filepath;
  argv[2] = NULL;
  execv(argv[0], argv);
}

void* malloc_wrapper(size_t size) {
  void* p = malloc(size);
  if (p == NULL) {
    puts("Failed to allocate memory");
    exit(1);
  }
  return p;
}

void print_item(item *i) {
  printf("Item %s: %s\n", i->name, i->descr_buf);
}

void list_items(void) {
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (items[i] != NULL) {
      items[i]->print_info(items[i]);
    }
  }
}

item* create_item(void) {
  char buf[32];
  item *i = malloc_wrapper(sizeof(item));
  i->print_info = print_item;

  printf("Input the name of the new item: ");
  fgets(i->name, MAX_NAME_LEN, stdin);
  i->name[strcspn(i->name, "\n")] = '\0';

  printf("Input the length of item description: ");
  fgets(buf, sizeof(buf), stdin);
  i->descr_len = strtol(buf, NULL, 10);

  if(i->descr_len > 128 || i->descr_len <= 0) {
    puts("Invalid description length");
    return NULL;
  }

  i->descr_buf = malloc_wrapper(i->descr_len);
  printf("Input the item description: ");
  fgets(i->descr_buf, i->descr_len, stdin);
  i->descr_buf[strcspn(i->descr_buf, "\n")] = '\0';

  return i;
}

void add_item(void) {
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (items[i] == NULL) {
      items[i] = create_item();
      break;
    }
  }
}

void delete_item(void) {
  char name[MAX_NAME_LEN];
  item *item;
  char *buf_ptr;

  printf("Input the name of the item to delete: ");
  fgets(name, MAX_NAME_LEN, stdin);
  name[strcspn(name, "\n")] = '\0';

  for (int i = 0; i < MAX_ITEMS; i++) {
    item = items[i];
    if (item != NULL && strncmp(name, item->name, MAX_NAME_LEN - 1) == 0) {
      buf_ptr = item->descr_buf;
      free(item);
      free(buf_ptr);
      break;
    }
  }
}

int main(void) {
  int choice;
  char buf[32];

  setvbuf(stdin, NULL, _IONBF, 0);
  setvbuf(stdout, NULL, _IONBF, 0);

  while (1) {
    puts("======== Menu ========");
    puts("(L) List items");
    puts("(A) Add item");
    puts("(D) Delete item");
    puts("(E) Exit");
    printf("> Input your choice: ");
    memset(buf, 0, sizeof(buf));
    fgets(buf, sizeof(buf), stdin);
    buf[strcspn(buf, "\n")] = '\0';
    if (strcmp(buf, "L") == 0) {
        list_items();
    } else if (strcmp(buf, "A") == 0) {
        add_item();
    } else if (strcmp(buf, "D") == 0) {
        delete_item();
    } else if (strcmp(buf, "E") == 0) {
        break;
    } else {
        puts("Invalid choice");
    }
  }

  return 0;
}
