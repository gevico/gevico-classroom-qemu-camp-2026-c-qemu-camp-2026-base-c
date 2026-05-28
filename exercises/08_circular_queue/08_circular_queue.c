#include <stdio.h>
#include <stdbool.h>

#define MAX_PEOPLE 50

typedef struct {
    int id;
} People;

typedef struct {
    People data[MAX_PEOPLE];
    int head;
    int tail;
    int count;
} Queue;

int main() {
    Queue q;
    int total_people=50;
    int report_interval=5;

    // TODO: 在这里添加你的代码
    // 初始化队列
    q.head = 0;
    q.tail = 0;
    q.count = 0;
    // 将50个人加入队列
    for (int i = 1; i <= total_people; i++) {
        q.data[q.tail].id = i;
        q.tail = (q.tail + 1) % MAX_PEOPLE;
        q.count++;
    }
    // 模拟约瑟夫环淘汰过程：前四人重新入队，第五人出队。
    while (q.count > 1) {
        for (int i = 0; i < report_interval - 1; i++) {
            People person = q.data[q.head];
            q.head = (q.head + 1) % MAX_PEOPLE;
            q.data[q.tail] = person;
            q.tail = (q.tail + 1) % MAX_PEOPLE;
        }
        int eliminated_id = q.data[q.head].id;
        q.head = (q.head + 1) % MAX_PEOPLE;
        q.count--;
        printf("淘汰: %d\n", eliminated_id);
    }
    printf("最后剩下的人是: %d\n", q.data[q.head].id);

    return 0;
}
