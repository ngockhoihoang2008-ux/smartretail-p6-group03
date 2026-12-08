# Test cases

## Bộ kiểm thử bắt buộc TC01–TC07 (đề bài mục 7)

Lệnh build: `g++ -std=c++17 -Wall -Wextra src/main.cpp -o bin/p6`. Đầu ra mong đợi đầy đủ của từng TC nằm trong `tests/expected/`.

Cột **Actual** ghi kết quả chạy chương trình đầy đủ trên `main` (T04–T10 và T14 đã merge, không có `approvals.csv`), lệnh build như trên, không có cảnh báo.

| ID | Tình huống | Input (lệnh chạy) | Expected | Actual |
| :--- | :--- | :--- | :--- | :--- |
| TC01 | Chạy đúng trên sample | `./bin/p6 data/sample S001 2026-08-21` | Đúng số và thứ tự như mục 6 đề bài, xem `tests/expected/TC01_sample_S001_2026-08-21.txt` | Toàn bộ đầu ra khớp từng dòng với `tests/expected/TC01_sample_S001_2026-08-21.txt` (so bằng `diff`, không khác dòng nào): report `15.00% (previous 20.67%, down 5.67 pts)`, `71.0M VND`, 3 cảnh báo, 3 hành động PENDING; TREND 3 ngày `- / HHM / -`; SUMMARY `1/3`, `2026-08-21 (15.00%)`, `1 days (2026-08-21 -> 2026-08-21)` ✅ |
| TC02 | S002 ngày 2026-08-10 nằm đúng cả 3 ngưỡng (stockout = 3, conversion = 20.00%, target = 80.00%) | `./bin/p6 data/full S002 2026-08-10` | Không có cảnh báo nào: `No alerts`, `No actions`, `Waiting for manager approval: 0` | `Conversion Rate : 20.00%`, `Target Achievement : 80.00%`, `Stock-out Products : 3`, `No alerts`, `Waiting for manager approval: 0` ✅ |
| TC03 | S002 thiếu ngày 2026-08-18 | `./bin/p6 data/full S002 2026-08-19` | `Compared with : 2026-08-17`; trong `SUMMARY`, chuỗi ngày có cảnh báo vẫn nối 08-17 → 08-19 vì tính theo ngày có dữ liệu | `Compared with : 2026-08-17`, `Conversion Rate : 27.08% (previous 21.67%, up 5.41 pts)` ✅. SUMMARY: `Longest alert streak : 4 days (2026-08-16 -> 2026-08-20)`, tức chuỗi 08-16, 08-17, 08-19, 08-20 vẫn nối qua ngày thiếu 08-18 ✅ |
| TC04 | Dòng sai: số âm, `target_revenue = 0` | `./bin/p6 data/full` và `./bin/p6 data/edge/dirty` | Bỏ qua dòng sai, in cảnh báo kèm số dòng ra `cerr`, chương trình không dừng | `data/full`: `Warning at line 91: Invalid Numeric Value` (orders = -3), `Warning at line 92: Invalid Numeric Value` (target_revenue = 0) ✅. `data/edge/dirty`: `Warning at line 3` (target_revenue = 0), dòng 2 hợp lệ vẫn được đọc ✅ |
| TC05 | Dữ liệu rỗng | `./bin/p6 data/edge/empty` | Báo không có dữ liệu, không crash | In `Error: No valid data found in data/edge/empty/daily_store.csv`, thoát mã 1, không crash ✅ |
| TC06 | S003 ngày 2026-08-15 có visitors = 0 | `./bin/p6 data/full S003 2026-08-15` | Conversion in `n/a`, không có `Low Conversion`, không chia cho 0, không được chọn làm "conversion thấp nhất" | `Conversion Rate : n/a (previous 14.57%)`, chỉ có `[MEDIUM] Sales Below Target 0.00% < threshold 80%`, không có Low Conversion ✅. Dòng TREND `2026-08-15   n/a      0.00%    2         M` ✅. SUMMARY `Lowest conversion : 2026-08-09 (13.58%)`, không chọn ngày n/a ✅. Ngày sau (08-16) in `(previous n/a)` ✅ |
| TC07 | Hai cảnh báo cùng mức HIGH | `./bin/p6 data/full S002 2026-08-12` | Giữ đúng thứ tự luật: `Inventory Issue` trước `Low Conversion` | `[HIGH] Inventory Issue 5 products out of stock` rồi `[HIGH] Low Conversion 19.60% < threshold 20%` ✅ (sample 08-21 cũng đúng thứ tự) |

## T07: previousDay, computeKPI

| # | Hàm | Dữ liệu (`data/full`) | Kết quả mong đợi | Kết quả chạy |
| :--- | :--- | :--- | :--- | :--- |
| 1 | `previousDay` | S002, `idx = 0` (ngày đầu tiên) | `-1` | `-1` ✅ |
| 2 | `previousDay` | S002, `idx = days.size()` (ngoài danh sách) | `-1` | `-1` ✅ |
| 3 | `previousDay` | S002 thiếu ngày `2026-08-18`, chọn `2026-08-19` | ngày liền trước là `2026-08-17`, không báo lỗi | `2026-08-17` ✅ |
| 4 | `computeKPI` | S003 `2026-08-15`: visitors = 0, orders = 0, revenue = 0 | `hasConversion = false`, `conversion = 0`, `target = 0.00`, không crash | đúng ✅ |
| 5 | `computeKPI` | S002 `2026-08-17`: visitors = 120, orders = 26, revenue = 67099999, target_revenue = 95000000 | `conversion = 21.67`, `target = 70.63` (không bị chia nguyên) | `21.67`, `70.63` ✅ |
| 6 | `previousDay` | S002, `idx = 1` | `0` | `0` ✅ |
| 7 | `previousDay` | S002, `idx = -1` (chỉ số âm) | `-1` | `-1` ✅ |

Cách chạy: viết tạm một `main()` gọi `loadDailyStore("data/full")`, lọc theo `store_id`, rồi gọi `previousDay()` / `computeKPI()` và in kết quả (`printf("%.2f")`).


## T03: createDayRecord, createAlert

| # | Hàm | Dữ liệu (nguồn) | Kết quả mong đợi | Kết quả chạy |
| :--- | :--- | :--- | :--- | :--- |
| 1 | `createDayRecord` | `("2026-08-21", "S001", 180, 27, 71000000, 100000000, 5)`. **Nguồn:** `data/sample/daily_store.csv` dòng 3 (cũng là dòng ví dụ ở mục 3 đề bài; ngày dùng cho đầu ra mẫu mục 6) | 7 trường gán đúng: `2026-08-21 S001 180 27 71000000 100000000 5` | `2026-08-21 S001 180 27 71000000 100000000 5` ✅|
| 2 | `createDayRecord` | S003 `2026-08-15`: visitors = 0, orders = 0, revenue = 0, target_revenue = 110000000, stockout = 2. **Nguồn:** `data/full/daily_store.csv` (ngày của TC06 trong đề bài) | giữ nguyên giá trị 0, không lỗi | `visitors=0 orders=0 revenue=0 target=110000000` ✅ |
| 3 | `createDayRecord` | revenue = 5000000000. **Nguồn:** giá trị tự đặt, không có trong dữ liệu, chọn lớn hơn giới hạn `int` (2 147 483 647) | `revenue = 5000000000`, không bị tràn số nhờ `long long` | `5000000000` ✅ |
| 4 | `createAlert` | `(3, "Inventory Issue", "5 products out of stock", "Check and restock shelves")`. **Nguồn:** đề bài mục 4 (bảng luật cảnh báo, luật 1) và mục 6 (dòng `[HIGH] Inventory Issue`) | 4 trường gán đúng, severity = 3 (HIGH) | `3 | Inventory Issue | 5 products out of stock | Check and restock shelves` ✅|
| 5 | `createAlert` | `(2, "Sales Below Target", "71.00% < threshold 80%", "Add staff support")`. **Nguồn:** đề bài mục 4 (luật 3) và mục 6 (dòng `[MEDIUM] Sales Below Target`) | severity = 2 (MEDIUM) | `2 \| Sales Below Target` ✅ |
| 6 | `createAlert` | Bản ghi của test 1, đưa vào `checkInventory()`. **Nguồn:** dữ liệu test 1 + hàm `checkInventory()` (T06) trong `src/main.cpp` | cảnh báo tạo bằng `createAlert` giống hệt cảnh báo của `checkInventory` | `true` ✅ |
| 7 | `createDayRecord` | Bản ghi thứ 2 do `loadDailyStore("data/sample")` (T04) đọc ra. **Nguồn:** `data/sample/daily_store.csv` dòng 3 | tạo lại bản ghi đúng `2026-08-21 S001`, visitors = 180, stockout = 5 | `2026-08-21 S001 visitors=180 stockout=5` ✅|

Cách chạy: tạo file tạm `bin/test_t03.cpp` (thư mục `bin/` nằm trong `.gitignore`, không commit), `#define main p6_main` rồi `#include "../src/main.cpp"`, viết `main()` riêng gọi `createDayRecord()` / `createAlert()` và in từng trường; biên dịch bằng `g++ -std=c++17 -Wall -Wextra bin/test_t03.cpp -o bin/test_t03`, chạy `./bin/test_t03` từ thư mục gốc của repo.

## T08: printReport

| # | Trường hợp | Dữ liệu | Kết quả mong đợi | Kết quả chạy |
| :--- | :--- | :--- | :--- | :--- |
| 1 | Báo cáo mẫu | `data/sample S001 2026-08-21` | Giống mục 6 đề bài | Giống ✅ |
| 2 | Ngày đầu tiên, không có ngày trước | `data/sample S001 2026-08-20` | Không in `(previous ...)`, `Compared with : none (no earlier data)`, không crash | Đúng ✅ |
| 3 | Ngày đang xét đóng cửa | `data/full S003 2026-08-15` | `Conversion Rate : n/a (previous 14.57%)` | Đúng ✅ |
| 4 | Ngày trước đóng cửa | `data/full S003 2026-08-16` | `Conversion Rate : 22.80% (previous n/a)` | Đúng ✅ |
| 5 | Không có cảnh báo | `data/full S002 2026-08-10` | `No alerts`, `No actions`, `Waiting for manager approval: 0` | Đúng ✅ |
