#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

/**
 * URL参数解析器
 * 输入：包含http/https超链接的字符串
 * 输出：解析出所有的key-value键值对，每行显示一个
 */

int parse_url(const char* url) {
    const char *query = strchr(url, '?');
    char buffer[512];

    if (query == NULL || strlen(query + 1) >= sizeof(buffer)) {
        return -1;
    }
    strcpy(buffer, query + 1);

    for (char *pair = strtok(buffer, "&"); pair != NULL; pair = strtok(NULL, "&")) {
        char *equals = strchr(pair, '=');
        if (equals == NULL) {
            continue;
        }
        *equals = '\0';
        printf("key = %s, value = %s\n", pair, equals + 1);
    }
    return 0;
}

int main() {
    const char* test_url = "https://cn.bing.com/search?name=John&age=30&city=New+York";

    printf("Parsing URL: %s\n", test_url);
    printf("Parameters:\n");

    parse_url(test_url);

    return 0;
}
