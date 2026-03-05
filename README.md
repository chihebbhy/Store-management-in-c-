# Store Management System — C++ Class Project

This project is a **console-based store management system** implemented in C++ as part of a **class project**. It allows the user to manage products, track inventory, perform sales, and save/load data from a text file.

---

## 🛠 Features

* **Product Management:** Add, remove, and update products.
* **Inventory Tracking:** Keep track of product quantities and re-stock as needed.
* **Search & Sort:** Search products by ID or category, sort by name or price.
* **Sales Management:** Sell products and update inventory accordingly.
* **Data Persistence:** Save and load product data from `produits.txt`.
* **Console Interaction:** Menu-driven interface for easy navigation.

---

## 🧩 How It Works

* **Initialization:** Reads product data from a text file and stores it in `vector`, `map`, and `set` containers.
* **Main Menu Loop:**

  1. Display menu options.
  2. Take user input and validate choice.
  3. Execute the corresponding action (add, delete, sell, sort, display, etc.).
  4. Repeat until the user chooses to quit.
* **Classes & Functors:**

  * `Produit`: Represents a product with ID, name, category, price, and quantity.
  * `ChercherParId` / `ChercherParCategorie`: Functors for searching products.
  * `TrierParNom` / `TrierParPrix`: Functors for sorting products.
* **Data Management:**

  * Uses **vector** for ordered product list.
  * Uses **map** for fast ID lookup.
  * Uses **set** to track unique categories.

---

## 🛠 Technologies & Concepts

* **C++ STL:** Vector, Map, Set, Algorithms (sort, find_if, remove_if).
* **File I/O:** Read/write product data in a structured text format.
* **Classes & Objects:** Encapsulation of product data and operations.
* **Functors:** Implement custom search and sort criteria.
* **Console I/O:** Menu-driven interface using `cin` and `cout`.
* **Error Handling:** Input validation and boundary checks for robust operations.

---

## 🎮 How to Run

1. Compile the C++ file using a C++ compiler:

```bash
g++ StoreManagement.cpp -o StoreManagement
```

2. Run the compiled executable:

```bash
./StoreManagement
```

3. Use the menu options to manage products, perform sales, and save your data.

---

## 📌 Notes

* Product data format in `produits.txt`: `id|name|category|price|quantity`
* Adding or updating products validates for positive IDs, prices, and quantities.
* The program maintains consistent state across **vector**, **map**, and **set**.

---

This project helped me gain experience in **object-oriented pr
