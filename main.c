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

void load_data(void) {
    FILE *f = fopen("products.txt", "r");
    if (f == NULL) return;
    fscanf(f, "%d", &total);
    for (int i = 0; i < N; i++) {
        fscanf(f, "%29s %d %d %d", items[i].name, &items[i].price, &items[i].stock, &items[i].sold);
    }
    fclose(f);
}

void save_data(void) {
    FILE *f = fopen("products.txt", "w");
    if (f == NULL) return;
    fprintf(f, "%d\n", total);
    for (int i = 0; i < N; i++) {
        fprintf(f, "%s %d %d %d\n", items[i].name, items[i].price, items[i].stock, items[i].sold);
    }
    fclose(f);
}

void write_log(char *name, int price) {
    FILE *f = fopen("log.txt", "a");
    if (f == NULL) return;
    fprintf(f, "%s %d원\n", name, price);
    fclose(f);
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

void give_change(void) {
    int coins[4] = {500, 100, 50, 10};
    if (money == 0) {
        printf("반환할 돈이 없습니다.\n");
        return;
    }
    printf("%d원 반환\n", money);
    for (int i = 0; i < 4; i++) {
        int count = money / coins[i];
        if (count > 0) printf("  %d원 x %d개\n", coins[i], count);
        money = money % coins[i];
    }
}

void buy(int n) {
    Product *p = &items[n];
    if (p->stock == 0) {
        printf("품절입니다.\n");
        return;
    }
    if (money < p->price) {
        printf("금액이 부족합니다. (%d원 부족)\n", p->price - money);
        return;
    }
    money -= p->price;
    p->stock--;
    p->sold++;
    total += p->price;
    write_log(p->name, p->price);
    printf("%s 구매 완료!\n", p->name);
    if (money > 0) give_change();
}

void show_sales(void) {
    printf("\n===== 매출 =====\n");
    for (int i = 0; i < N; i++) {
        printf("%-10s %d개 판매, %d원\n", items[i].name, items[i].sold, items[i].sold * items[i].price);
    }
    printf("총 매출: %d원\n", total);
}

void admin_mode(void) {
    int pw, n, amount;
    printf("비밀번호: ");
    scanf("%d", &pw);
    if (pw != 1234) {
        printf("비밀번호가 틀렸습니다.\n");
        return;
    }
    printf("재고를 채울 상품 번호(1~%d): ", N);
    scanf("%d", &n);
    if (n < 1 || n > N) {
        printf("잘못된 번호입니다.\n");
        return;
    }
    printf("추가 수량: ");
    scanf("%d", &amount);
    if (amount > 0) {
        items[n - 1].stock += amount;
        printf("%s 재고: %d개\n", items[n - 1].name, items[n - 1].stock);
    }
}

int main(void) {
    char c;
    init_items();
    load_data();

    while (1) {
        show_menu();
        scanf(" %c", &c);

        if (c == 'a') money += 10;
        else if (c == 'b') money += 50;
        else if (c == 'c') money += 100;
        else if (c == 'd') money += 500;
        else if (c == 'r') give_change();
        else if (c == 's') show_sales();
        else if (c == 'x') {
            init_items();
            money = 0;
            printf("자판기가 초기화되었습니다.\n");
        }
        else if (c == 'm') admin_mode();
        else if (c == 'q') {
            give_change();
            save_data();
            printf("종료합니다.\n");
            break;
        }
        else if (c >= '1' && c <= '0' + N) buy(c - '1');
        else printf("잘못된 입력입니다.\n");
    }
    return 0;
}
