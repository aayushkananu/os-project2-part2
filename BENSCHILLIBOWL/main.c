#include <stdio.h>
#include <unistd.h>
#include <pthread.h>

#include "BENSCHILLIBOWL.h"

#define BENSCHILLIBOWL_SIZE    100
#define NUM_CUSTOMERS          90
#define NUM_COOKS              10
#define ORDERS_PER_CUSTOMER    3
#define EXPECTED_NUM_ORDERS    NUM_CUSTOMERS * ORDERS_PER_CUSTOMER

BENSCHILLIBOWL *bcb;

void* BENSCHILLIBOWLCustomer(void* tid) {
    int customer_id = (int)(long) tid;

    for (int i = 0; i < ORDERS_PER_CUSTOMER; i++) {
        Order* order = (Order*) malloc(sizeof(Order));
        order->menu_item   = PickRandomMenuItem();
        order->customer_id = customer_id;
        order->next        = NULL;

        int order_num = AddOrder(bcb, order);
        printf("Customer #%d placed order #%d: %s\n",
               customer_id, order_num, order->menu_item);
    }
    return NULL;
}

void* BENSCHILLIBOWLCook(void* tid) {
    int cook_id = (int)(long) tid;
    int orders_fulfilled = 0;

    Order* order;
    while ((order = GetOrder(bcb)) != NULL) {
        printf("Cook #%d fulfilled order #%d: %s\n",
               cook_id, order->order_number, order->menu_item);
        free(order);
        orders_fulfilled++;
    }

    printf("Cook #%d fulfilled %d orders\n", cook_id, orders_fulfilled);
    return NULL;
}

int main() {
    srand(time(NULL));

    bcb = OpenRestaurant(BENSCHILLIBOWL_SIZE, EXPECTED_NUM_ORDERS);

    pthread_t customers[NUM_CUSTOMERS];
    pthread_t cooks[NUM_COOKS];

    for (int i = 0; i < NUM_COOKS; i++)
        pthread_create(&cooks[i], NULL, BENSCHILLIBOWLCook, (void*)(long) i);

    for (int i = 0; i < NUM_CUSTOMERS; i++)
        pthread_create(&customers[i], NULL, BENSCHILLIBOWLCustomer, (void*)(long) i);

    for (int i = 0; i < NUM_CUSTOMERS; i++)
        pthread_join(customers[i], NULL);

    for (int i = 0; i < NUM_COOKS; i++)
        pthread_join(cooks[i], NULL);

    CloseRestaurant(bcb);
    return 0;
}
```

---

## How the pieces connect

**Shared queue flow:**
```
Customer threads → AddOrder() → [linked list queue] → GetOrder() → Cook threads