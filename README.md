# Smart Canteen Billing System

**C Programming Mini Project | B.Tech CSE (Semester 1)**

**Team:** CodeX | **Batch:** B-31

**Members:**  Kushagra Pant (SAP ID 590038898), Ravi Darmal (SAP ID 590039177), Dhairya Dogra (SAP ID 590037060).

## Problem statement
Build a menu-driven C application that loads canteen items, unit prices, and live stock counts from an external file (`menu.txt`), allows a user to order multiple items while blocking orders once stock reaches `0`, applies a student discount and GST, prints an itemized receipt, saves billing history to `bills.txt`, and supports updating item stock directly in `menu.txt`.

## Features
- **File-Based Menu & Live Stock (`menu.txt`):** Loads item IDs, names, unit prices (in Rupees), and available stock counts at startup via `loadMenu()`, and saves updated stock back to `menu.txt` via `saveMenu()`.
- **Zero-Stock Order Blocking:** Displays `[OUT OF STOCK]` when an item's stock hits `0` and rejects further orders for that item or quantities exceeding remaining stock.
- **Stock Update Management:** Option `4` (`updateStock()`) lets canteen staff restock or adjust item quantities and immediately persists the updated inventory to `menu.txt`.
- **Multi-Item Ordering & Billing:** Accumulates quantities across repeated item selections (`1`–`N` to add items, `0` to finish), applies a 10% student discount (`1 = Yes`, `0 = No`), adds 5% GST on the discounted subtotal, and prints an itemized receipt.
- **Persistent Billing History (`bills.txt`):** Appends completed bill summaries to `bills.txt` and displays past transactions via Option `3` (`viewHistory()`).
- **Input Validation:** Rejects non-numeric entries, out-of-range item numbers, invalid quantities, out-of-stock selections, and invalid student flags cleanly using `clearInput()`.

## Implementation and C concepts
`items[MAX_ITEMS][40]`, `prices[MAX_ITEMS]`, and `stock[MAX_ITEMS]` store loaded menu records. `loadMenu()` and `saveMenu()` synchronize item names, prices, and stock with `menu.txt` using `fscanf()` and `fprintf()`. `generateBill()` tracks cart quantities in `qty[MAX_ITEMS]`, checks `remainingStock = stock[idx] - qty[idx]` to prevent ordering when stock is `0`, deducts confirmed quantities from `stock[]`, updates `menu.txt`, and appends receipt summaries to `bills.txt`. `updateStock()` updates `stock[]` and writes changes to `menu.txt`, while `viewHistory()` reads `bills.txt` line by line with `fgets()`.

C concepts used (1st-semester core): `#define` constants, 1D and 2D character/numeric arrays, user-defined functions, `for`, `while`, and `do-while` loops, `if`/`else`, `switch`, arithmetic expressions, `scanf`, `getchar`, file pointers, `fopen`, `fscanf`, `fprintf`, `fgets`, and `fclose`.

## Algorithm / pseudocode
1. Open `menu.txt` in `loadMenu()` and read item IDs, names, prices, and stock counts into arrays.
2. Display a repeating 5-option menu: `1. Generate New Bill`, `2. View Canteen Menu`, `3. View Billing History`, `4. Update Item Stock`, `5. Exit`.
3. For a new bill (`generateBill()`), loop to read item numbers (`1`–`N`, or `0` to finish). Check remaining stock; if `0`, reject with `OUT OF STOCK`. Otherwise validate requested quantity against available stock and add to cart.
4. Read student status (`1` or `0`), deduct ordered quantities from `stock[]`, save updated stock to `menu.txt` via `saveMenu()`, and compute subtotal, 10% student discount, 5% GST, and final payable amount.
5. Print the itemized receipt and append a summary line to `bills.txt`.
6. For billing history (`viewHistory()`), open `bills.txt` for reading and print each saved transaction line.
7. For stock updates (`updateStock()`), read an item number and quantity adjustment, prevent negative totals, update `stock[]`, and save to `menu.txt`.

## Flowchart
![Program flowchart](flowchart.png)

## Data files (`menu.txt` & `bills.txt`)
`menu.txt` stores one item per line in the format `ID Name Price Stock`:
```text
1 Masala_Chai 15.00 8
2 Samosa 20.00 8
3 Veg_Sandwich 45.00 9
4 Paneer_Roll 70.00 12
5 Cold_Coffee 50.00 22
6 Maggi_Noodles 40.00 20
7 Chole_Bhature 80.00 6
8 Mineral_Water 20.00 40
```

## Compile and run (GCC)
```bash
gcc -std=c11 -Wall -Wextra main.c -o main
./main
```
On Windows (MinGW/MSYS2):
```powershell
gcc -std=c11 -Wall -Wextra main.c -o main.exe
.\main.exe
```
Ensure `menu.txt` is in the same working directory as the compiled executable. `bills.txt` is appended automatically when bills are generated.

## Sample tests and results
All test scenarios were verified against the compiled binary (`gcc -std=c11 -Wall -Wextra`), covering file-based menu loading, stock deduction, zero-stock order blocking, stock updates, and bill history persistence. See [`test_cases.csv`](test_cases.csv) for the full record.

| Test | Scenario | Expected result | Verification |
|---|---|---|---|
| TC01 | Single item (2x Masala Chai), student | Rs. 28.35 & stock reduced by 2 in `menu.txt` | PASS |
| TC02 | Single item (2x Masala Chai), non-student | Rs. 31.50 & stock reduced by 2 in `menu.txt` | PASS |
| TC03 | Multi-item (3x Samosa + 1x Cold Coffee), student | Rs. 103.95 | PASS |
| TC04 | Multi-item (2x Paneer Roll + 2x Mineral Water), non-student | Rs. 189.00 | PASS |
| TC05 | Same item added twice (3x Maggi Noodles), student | Rs. 113.40 | PASS |
| TC06 | Order item when stock is `0` | `Sorry! <Item> is OUT OF STOCK. Cannot order.` | PASS |
| TC07 | Order quantity exceeding available stock | `Invalid quantity! Only <X> available.` | PASS |
| TC08 | Restock item via Option 4 (`updateStock()`) | Stock updated in memory and saved to `menu.txt` | PASS |
| TC09 | Finish order with 0 items | `No items ordered. Returning to menu.` | PASS |
| TC10 | Alphabetic menu input | `Invalid input! Try again.` | PASS |
| TC11 | Unknown menu option (`9`) | `Invalid choice!` | PASS |
| TC12 | Billing history persistence (`bills.txt`) | `------- BILLING HISTORY -------` | PASS |

## Output screenshots

**Student bill receipt: 3x Samosa + 1x Cold Coffee (Rs. 103.95)**  
![Student bill receipt](screenshots/bill_student.png)

**Stock update feature (`menu.txt` synchronized)**  
![Stock update](screenshots/stock_update.png)

**Saved billing history (`bills.txt`)**  
![Billing history](screenshots/history.png)

**Input validation & zero-stock order prevention**  
![Invalid input and zero-stock handling](screenshots/invalid_input.png)

## Limitations and future scope
- Item names in `menu.txt` use underscores (e.g., `Masala_Chai`) so `fscanf()` parses single-token strings cleanly.
- Invalid numeric input inside `generateBill()` returns to the main menu instead of re-prompting mid-order.
- Future work: support adding/removing menu items dynamically, timestamping bills in `bills.txt`, and searching saved bills by bill number or date.

## Presentation
See [`Smart Canteen Billing System.pptx`](Smart%20Canteen%20Billing%20System.pptx) for the project presentation.
