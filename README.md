# Restaurant Order Management

A C++ command-line simulation of a restaurant counter. It tracks menu prices and table capacity, assigns new orders to available tables, and updates order and table states as time advances. It handles payments and queries for an individual order, a table, or the whole restaurant.

## Build and run

Build the main simulation with GCC in GNU C++ mode. The alternate implementations each have their own entry point and can be built separately. [Variants](variants/)

```bash
g++ -std=gnu++17 src/restaurant_counter.cpp -o restaurant-counter
./restaurant-counter
```

The program reads from standard input. The first line contains the number of commands, menu items, and tables. Enter the menu items as name-price pairs, then the table capacities. Commands include `order`, `payment`, `order-status`, `table-status`, and `general-status`. Timestamps use `HH:MM`.
