// hash_table.c
#include "myhash.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// djb2 哈希函数（经典字符串哈希，分布均匀）
unsigned long hash_function(const char *str) {
  unsigned long hash = 5381;
  int c;
  while ((c = *str++))
    hash = ((hash << 5) + hash) + c; // hash * 33 + c
  return hash;
}

// 创建哈希表
HashTable *create_hash_table() {
  return calloc(1, sizeof(HashTable));
}

// 释放单个节点
void free_node(HashNode *node) {
  if (node) {
    free(node->key);
    free(node->value);
    free(node);
  }
}

// 释放整个哈希表
void free_hash_table(HashTable *table) {
  if (!table)
    return;
  for (int i = 0; i < HASH_TABLE_SIZE; i++) {
    HashNode *curr = table->buckets[i];
    while (curr) {
      HashNode *tmp = curr;
      curr = curr->next;
      free_node(tmp);
    }
  }
  free(table);
}

// 插入键值对
int hash_table_insert(HashTable *table, const char *key, const char *value) {
  if (!table || !key || !value)
    return 0;

  unsigned long hash = hash_function(key) % HASH_TABLE_SIZE;
  HashNode *node = table->buckets[hash];

  while (node != NULL) {
    if (strcmp(node->key, key) == 0) {
      char *replacement = malloc(strlen(value) + 1);
      if (replacement == NULL)
        return 0;
      strcpy(replacement, value);
      free(node->value);
      node->value = replacement;
      return 1;
    }
    node = node->next;
  }
  node = malloc(sizeof(*node));
  if (node == NULL)
    return 0;
  node->key = malloc(strlen(key) + 1);
  node->value = malloc(strlen(value) + 1);
  if (node->key == NULL || node->value == NULL) {
    free_node(node);
    return 0;
  }
  strcpy(node->key, key);
  strcpy(node->value, value);
  node->next = table->buckets[hash];
  table->buckets[hash] = node;

  return 1;
}

// 查找键
const char *hash_table_lookup(HashTable *table, const char *key) {
  if (!table || !key)
    return NULL;

  unsigned long hash = hash_function(key) % HASH_TABLE_SIZE;
  HashNode *node = table->buckets[hash];

  while (node != NULL) {
    if (strcmp(node->key, key) == 0)
      return node->value;
    node = node->next;
  }

  return NULL; // 未找到
}
