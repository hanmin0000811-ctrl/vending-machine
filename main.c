#include <stdio.h>
#include <string.h>

#define N 8
#define STOCK 5

typedef struct {
    char name[30];
    int price;
    int stock;
    int sold;
} Product;

Product items[N];
int money = 0;
int total = 0;

void init_items(void) {
    char *names[N] = {"코카콜라", "사이다", "박카스", "비타500", "오렌지주스", "레몬주스", "사과주스", "맥콜"};
    int prices[N] = {700, 700, 500, 600, 1000, 800, 800, 600};
    for (int i = 0; i < N; i++) {
        strcpy(items[i].name, names[i]);
        items[i].price = prices[i];
        items[i].stock = STOCK;
        items[i].sold = 0;
    }
    total = 0;
}

void show_menu(void) {
    printf("\n===== 자판기 =====\n");
    for (int i = 0; i < N; i++) {
        printf("%d. %-10s %5d원 ", i + 1, items[i].name, items[i].price);
        if (items[i].stock == 0) printf("[품절]\n");
        else printf("(재고 %d)\n", items[i].stock);
    }
    printf("------------------\n");
    printf("투입 금액: %d원\n", money);
    printf("a:10원 b:50원 c:100원 d:500원\n");
    printf("r:반환 s:매출 x:초기화 m:관리자 q:종료\n");
    printf("상품 번호(1~%d) 입력 시 구매\n", N);
    printf("선택: ");
}

int main(void) {
    char c;
    init_items();
    show_menu();
    return 0;
}
