# Restaurant Ordering System - Part2: Thread Synchronization with Monitors & Condition Variables

**Author:** Aayushka Budhathoki  


---

## Overview

This project simulates a restaurant ordering system using POSIX threads (`pthread`).
Customers and Cooks run as concurrent threads sharing a bounded order queue.
A mutex lock and two condition variables act as a monitor to prevent race conditions
and ensure the queue is never over-filled or read when empty.

---

## How It Works

A global `BENSCHILLIBOWL` restaurant struct holds a linked-list queue of `Order`
structs, protected by a single mutex. Two condition variables coordinate access:

- `can_add_orders` — blocks a customer when the queue is full
- `can_get_orders` — blocks a cook when the queue is empty

When a customer adds an order it signals `can_get_orders`. When a cook removes
an order it signals `can_add_orders`. When all expected orders have been fulfilled,
a broadcast on `can_get_orders` wakes every waiting cook so they can exit cleanly.

---

## Threads

| Thread | Role |
|---|---|
| **Customer** | Allocates an order, picks a random menu item, calls `AddOrder` |
| **Cook** | Calls `GetOrder` in a loop, fulfills each order, exits when `NULL` is returned |

---

## Files

| File | Description |
|---|---|
| `BENSCHILLIBOWL.c` | Queue logic, mutex/condition variable management, open/close restaurant |
| `BENSCHILLIBOWL.h` | Struct definitions for `Order`, `MenuItem`, and `BENSCHILLIBOWL` — do not modify |
| `main.c` | Thread creation, joining, and program entry point |
| `BENSCHILLIBOWL_ref` | Provided reference binary for output comparison |

---

## Configuration

Constants defined at the top of `main.c` control the simulation scale:
```c
#define BENSCHILLIBOWL_SIZE     100   // max orders in queue at once
#define NUM_CUSTOMERS            90   // number of customer threads
#define NUM_COOKS                10   // number of cook threads
#define ORDERS_PER_CUSTOMER       3   // orders each customer places
#define EXPECTED_NUM_ORDERS      270  // NUM_CUSTOMERS * ORDERS_PER_CUSTOMER
```

---

## Usage
```bash
gcc -o bcb main.c BENSCHILLIBOWL.c -lpthread
./bcb

# Compare against reference implementation
./BENSCHILLIBOWL_ref
```

---

## Key Concepts

- **`pthread_mutex_lock/unlock`** — ensures only one thread modifies the queue at a time
- **`pthread_cond_wait`** — atomically releases the lock and blocks until signaled
- **`pthread_cond_signal`** — wakes one waiting thread after a state change
- **`pthread_cond_broadcast`** — wakes all waiting cook threads when no orders remain
- **`pthread_create / pthread_join`** — launches and synchronizes all threads
- **Cooks created before customers** — ensures cooks are ready to consume before
  customers begin filling the queue

---

## Queue Design

Orders are stored as a singly linked list. `AddOrderToBack` traverses to the tail
to maintain FIFO ordering. `GetOrder` always pulls from the head. Each order node
is heap-allocated by the customer and freed by the cook after fulfillment.
```
HEAD → [Order #1] → [Order #2] → [Order #3] → NULL
        ↑ GetOrder pulls from here     ↑ AddOrderToBack appends here
```

---

## Outside Assistance

Development of this solution was assisted by my friend, Angel and the use of Copilot for debugging help.
