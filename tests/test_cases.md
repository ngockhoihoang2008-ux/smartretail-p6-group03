# Test cases

## T07: previousDay, computeKPI

| # | Hàm | Dữ liệu (`data/full`) | Kết quả mong đợi | Kết quả chạy |
| :--- | :--- | :--- | :--- | :--- |
| 1 | `previousDay` | S002, `idx = 0` (ngày đầu tiên) | `-1` | `-1` ✅ |
| 2 | `previousDay` | S002, `idx = days.size()` (ngoài danh sách) | `-1` | `-1` ✅ |
| 3 | `previousDay` | S002 thiếu ngày `2026-08-18`, chọn `2026-08-19` | ngày liền trước là `2026-08-17`, không báo lỗi | `2026-08-17` ✅ |
| 4 | `createAlert` | `(3, "Inventory Issue", "5 products out of stock", "Check and restock shelves")`. **Nguồn:** đề bài mục 4 (bảng luật cảnh báo, luật 1) và mục 6 (dòng `[HIGH] Inventory Issue`) | 4 trường gán đúng, severity = 3 (HIGH) | `3 \| Inventory Issue \| 5 products out of stock \| Check and restock shelves` ✅|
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
