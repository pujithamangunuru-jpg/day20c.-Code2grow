#include <stdio.h>

int id[20], q[20], p[20], n = 0;
int r[3][3];

void add() {
    int i, x, y, z, f = 0;
    printf("Enter Product ID: ");
    scanf("%d", &x);

    for (i = 0; i < n; i++) {
        if (id[i] == x) {
            f = 1;
            break;
        }
    }

    if (f == 1) {
        printf("Duplicate ID\n");
        return;
    }

    printf("Enter Quantity: ");
    scanf("%d", &y);
    printf("Enter Price: ");
    scanf("%d", &z);

    if (y <= 0 || z <= 0) {
        printf("Invalid Input\n");
        return;
    }

    if (n >= 20) {
        printf("Product limit reached!\n");
        return;
    }

    id[n] = x;
    q[n] = y;
    p[n] = z;
    n++;

    printf("Product Added\n");
}

void search() {
    int x, i, f = -1;
    printf("Enter Product ID: ");
    scanf("%d", &x);

    for (i = 0; i < n; i++) {
        if (id[i] == x) {
            f = i;
            break;
        }
    }

    if (f == -1) {
        printf("Not Found\n");
        return;
    }

    printf("ID: %d\n", id[f]);
    printf("Qty: %d\n", q[f]);
    printf("Price: %d\n", p[f]);
}

void upd() {
    int x, i, c, v;
    printf("Enter Product ID: ");
    scanf("%d", &x);

    int f = -1;
    for (i = 0; i < n; i++) {
        if (id[i] == x) {
            f = i;
            break;
        }
    }

    if (f == -1) {
        printf("Not Found\n");
        return;
    }

    printf("1. Increase\n");
    printf("2. Decrease\n");
    printf("Enter choice: ");
    scanf("%d", &c);

    printf("Enter value: ");
    scanf("%d", &v);

    if (v <= 0) {
        printf("Invalid\n");
        return;
    }

    if (c == 1) {
        q[f] += v;
    } else if (c == 2) {
        if (q[f] - v < 0) {
            printf("Invalid\n");
            return;
        }
        q[f] -= v;
    }

    printf("Updated\n");
}

void rack() {
    int i, j;
    int mx = r[0][0], mn = r[0][0];
    int mxi = 0, mxj = 0, mni = 0, mnj = 0;
    int sum = 0;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (r[i][j] > mx) {
                mx = r[i][j];
                mxi = i;
                mxj = j;
            }
            if (r[i][j] < mn) {
                mn = r[i][j];
                mni = i;
                mnj = j;
            }
            sum += r[i][j];
        }
    }

    printf("Max: %d at (%d,%d)\n", mx, mxi, mxj);
    printf("Min: %d at (%d,%d)\n", mn, mni, mnj);
    printf("Total: %d\n", sum);
}

void val() {
    if (n == 0) {
        printf("No products available\n");
        return;
    }

    int i;
    int hv = q[0] * p[0], lv = q[0] * p[0];
    int hi = 0, li = 0;
    int t = 0;

    for (i = 0; i < n; i++) {
        int sv = q[i] * p[i];
        t += sv;

        if (sv > hv) {
            hv = sv;
            hi = i;
        }
        if (sv < lv) {
            lv = sv;
            li = i;
        }

        printf("ID %d StockValue %d\n", id[i], sv);
    }

    printf("Highest Value ID %d (%d)\n", id[hi], hv);
    printf("Lowest Value ID %d (%d)\n", id[li], lv);
    printf("Total Warehouse Value %d\n", t);
}

void disp() {
    if (n == 0) {
        printf("No products available\n");
        return;
    }

    int i;
    printf("ID   Qty   Price   StockValue\n");
    for (i = 0; i < n; i++) {
        int sv = q[i] * p[i];
        printf("%d   %d   %d   %d\n", id[i], q[i], p[i], sv);
    }
}

int main() {
    int i, j;
    printf("Enter 3x3 Rack Matrix:\n");
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            scanf("%d", &r[i][j]);
        }
    }

    while (1) {
        int c;
        printf("\n===== MENU =====\n");
        printf("1 Add Product\n");
        printf("2 Search Product\n");
        printf("3 Update Quantity\n");
        printf("4 Rack Report\n");
        printf("5 Stock Value Report\n");
        printf("6 Display All Products\n");
        printf("7 Exit\n");
        printf("Enter choice: ");
        scanf("%d", &c);

        switch (c) {
            case 1: add(); break;
            case 2: search(); break;
            case 3: upd(); break;
            case 4: rack(); break;
            case 5: val(); break;
            case 6: disp(); break;
            case 7: return 0;
            default: printf("Invalid\n");
        }
    }

    return 0;
}
