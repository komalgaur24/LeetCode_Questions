typedef struct {
    int n;
    int discount;
    int count;
    int prices[201];
} Cashier;

Cashier* cashierCreate(int n, int discount, int* products, int productsSize, int* prices, int pricesSize) {
    Cashier* obj = (Cashier*)calloc(1, sizeof(Cashier));
    obj->n = n;
    obj->discount = discount;
    obj->count = 0;
    for (int i = 0; i < productsSize; i++) {
        obj->prices[products[i]] = prices[i];
    }
    return obj;
}

double cashierGetBill(Cashier* obj, int* product, int productSize, int* amount, int amountSize) {
    obj->count++;
    double total = 0.0;
    for (int i = 0; i < productSize; i++) {
        total += (double)obj->prices[product[i]] * amount[i];
    }
    if (obj->count % obj->n == 0) {
        total *= (100.0 - obj->discount) / 100.0;
    }
    return total;
}

void cashierFree(Cashier* obj) {
    free(obj);
}