# Kiến trúc Hệ thống – SmartRetail Đề P6: Store Intelligence & Alert Engine (Nhóm 03)

- **Task:** `T12` – Tài liệu kiến trúc tổng thể, sơ đồ hàm & thuật toán *(Bản nháp kiến trúc khung chuẩn)*
- **Người thực hiện:** Nguyễn Quốc Bảo (`lngqb-1107`)
- **Reviewer:** Hoàng Ngọc Khôi (`ngockhoihoang2008-ux`)
- **Mã nguồn chính:** [`src/main.cpp`](../src/main.cpp)

---

## 1. Luồng xử lý tổng thể & Danh mục Flowchart

### 1.1. Sơ đồ luồng xử lý tổng thể (End-to-End Pipeline)

Chương trình hoạt động theo mô hình đường ống tuần tự (sequential pipeline) gồm 6 bước rõ ràng từ đọc tham số dòng lệnh, nạp & lọc dữ liệu CSV, truy vấn cửa hàng/ngày, tính toán KPI & đánh giá cảnh báo cho tới kết xuất báo cáo:

![Sơ đồ luồng xử lý tổng thể](images/T12-overall-flow.drawio.png)

**Tóm tắt các bước thực thi tuần tự:**
1. **Nhận tham số CLI (`T10`):** Đọc `<data_dir> [store_id] [date]` (mặc định `store_id = "S001"`, `date` = ngày mới nhất của cửa hàng).
2. **Nạp & lọc dòng lỗi CSV (`T04`):** `loadDailyStore(dataDir)` đọc `daily_store.csv`, bỏ qua dòng sai và ghi cảnh báo kèm số dòng ra `cerr`.
3. **Lọc cửa hàng & sắp xếp ngày (`T05`):** `filterByStore(records, storeId)` trích xuất dữ liệu của cửa hàng và sắp xếp tăng dần theo `date` bằng Bubble Sort. Nếu danh sách rỗng thì báo lỗi ra `cerr` và dừng.
4. **Xác định ngày cần báo cáo (`T05`):** Lấy phần tử cuối (nếu không truyền `date`) hoặc tìm kiếm nhị phân đệ quy `findDay(days, date)`. Nếu trả về `-1` thì báo lỗi ra `cerr` và dừng.
5. **Tính KPI & đánh giá cảnh báo (`T07` & `T06`):** `previousDay()` tìm ngày liền trước, `computeKPI()` tính `conversion` và `target`, còn `evaluateDay()` kiểm tra 3 luật cảnh báo và sắp xếp ổn định bằng `sortAlerts()`.
6. **Kết xuất báo cáo (`T08` & `T09`):** `printReport()` in báo cáo ngày + cảnh báo + hành động `PENDING`; `printTrend()` và `printSummary()` duyệt toàn bộ chuỗi ngày để in bảng xu hướng và tổng kết.

### 1.2. Danh mục tài liệu Flowchart & Pseudocode chi tiết

Toàn bộ sơ đồ khối (`.drawio.png`) và mã giả của các mô-đun cốt lõi được lưu trữ tại thư mục `docs/flowcharts/`:

| Mã Task | Mô-đun / Các hàm chính | Người phụ trách | Tài liệu Flowchart & Pseudocode | Trạng thái |
| :--- | :--- | :--- | :--- | :--- |
| **T03** | Khai báo cấu trúc dữ liệu `DayRecord`, `Alert` | Hiền | *(Đang cập nhật sơ đồ cấu trúc tại `docs/flowcharts/`)* | Đã có `struct` trong `main.cpp` |
| **T04** | `loadDailyStore()`, `splitBycomma()`, `parseNonNegativeLong()`, `isValidDate()` | Khôi | [`flowcharts/T04-loadDailyStore.md`](flowcharts/T04-loadDailyStore.md) | Đã merge (`#5`, `#11`) |
| **T05** | `filterByStore()`, `findDay()`, `binarySearchDay()` | Khôi | [`flowcharts/T05-filter-findDay.md`](flowcharts/T05-filter-findDay.md) | Đã merge (`#12`) |
| **T06** | **Hàm lõi:** `evaluateDay()`, `checkInventory()`, `checkConversion()`, `checkTarget()`, `sortAlerts()`, `formatRate()` | Bảo | [`flowcharts/T06-alerts.md`](flowcharts/T06-alerts.md) | Đã merge (`#7`) |
| **T07** | `previousDay()`, `computeKPI()` | Long | [`flowcharts/T07-previousDay-computeKPI.md`](flowcharts/T07-previousDay-computeKPI.md) | Đã merge (`#4`, `#13`, `#14`) |
| **T08** | `printReport()` (`DAILY STORE REPORT`, `ALERTS`, `RECOMMENDED ACTIONS`) | Long | *(Dự kiến bổ sung `flowcharts/T08-printReport.md`)* | Dự kiến |
| **T09** | `printTrend()`, `printSummary()` (`TREND`, `SUMMARY`) | Bảo | *(Dự kiến bổ sung `flowcharts/T09-trend-summary.md`)* | Dự kiến |
| **T10** | `main()` – Điều phối tham số CLI & ghép luồng chính | Khôi | *(Dự kiến bổ sung `flowcharts/T10-main.md`)* | Dự kiến |

### 1.3. Flowchart & Pseudocode tóm tắt của hàm lõi `evaluateDay()` (`T06`)

*(Chi tiết đầy đủ 5 sơ đồ luật con và Bubble Sort xem tại [`flowcharts/T06-alerts.md`](flowcharts/T06-alerts.md))*

![Flowchart hàm lõi evaluateDay](flowcharts/T06-evaluateDay.drawio.png)

```text
FUNCTION evaluateDay(d):
    alerts <- empty vector<Alert>
    Alert alert
    IF checkInventory(d, alert) THEN      // Luật 1 [HIGH]: stockout_products > 3
        alerts.push_back(alert)
    IF checkConversion(d, alert) THEN     // Luật 2 [HIGH]: visitors > 0 AND conversion < 20%
        alerts.push_back(alert)
    IF checkTarget(d, alert) THEN         // Luật 3 [MEDIUM]: target < 80%
        alerts.push_back(alert)
    CALL sortAlerts(alerts)               // Bubble Sort ổn định: HIGH (3) trước MEDIUM (2)
    RETURN alerts
```

---

## 2. Sơ đồ cây gọi hàm dự kiến (Function Call Hierarchy)

### 2.1. Sơ đồ phân rã hàm từ `main()`

![Sơ đồ cây gọi hàm dự kiến](images/T12-call-tree.drawio.png)

```text
main(argc, argv) [T10]
├── loadDailyStore(dataDir) [T04]
│   ├── splitBycomma(line)
│   ├── isValidDate(date)
│   │   └── parseNonNegativeLong(text, result)
│   └── parseNonNegativeLong(text, result)
├── filterByStore(records, storeId) [T05]
├── findDay(days, targetDate) [T05]
│   └── binarySearchDay(days, targetDate, left, right)  [Đệ quy]
├── printReport(days, idx) [T08 - dự kiến]
│   ├── previousDay(days, idx) [T07]
│   ├── computeKPI(d, conversion, hasConversion, target) [T07]
│   └── evaluateDay(d) [T06]
│       ├── checkInventory(d, alert)
│       ├── checkConversion(d, alert)
│       │   └── formatRate(value)
│       ├── checkTarget(d, alert)
│       │   └── formatRate(value)
│       └── sortAlerts(alerts)  [Bubble Sort ổn định]
├── printTrend(days) [T09 - dự kiến]
│   ├── computeKPI(d, conversion, hasConversion, target) [T07]
│   └── evaluateDay(d) [T06]
└── printSummary(days) [T09 - dự kiến]
    ├── computeKPI(d, conversion, hasConversion, target) [T07]
    └── evaluateDay(d) [T06]
```

### 2.2. Bảng đặc tả chữ ký hàm trong [`src/main.cpp`](../src/main.cpp)

| Task | Chữ ký hàm | Đầu vào chính | Đầu ra / Tác dụng | Trạng thái |
| :--- | :--- | :--- | :--- | :--- |
| **T04** | `vector<string> splitBycomma(const string& line)` | 1 dòng văn bản CSV | `vector<string>` các cột tách theo dấu `,` | Đã cài đặt |
| **T04** | `bool parseNonNegativeLong(const string& text, long long& result)` | Chuỗi số & biến tham chiếu kết quả | `true` nếu chuỗi toàn chữ số `0–9` không âm; gán vào `result` | Đã cài đặt |
| **T04** | `bool isValidDate(const string& date)` | Chuỗi ngày | `true` nếu đúng khuôn dạng `YYYY-MM-DD`, tháng `1..12`, ngày `1..31` | Đã cài đặt |
| **T04** | `vector<DayRecord> loadDailyStore(const string& dataDir)` | Đường dẫn thư mục dữ liệu | Danh sách bản ghi hợp lệ; in cảnh báo dòng lỗi ra `cerr` | Đã cài đặt |
| **T05** | `vector<DayRecord> filterByStore(const vector<DayRecord>& records, const string& storeId)` | Toàn bộ bản ghi & mã cửa hàng | Danh sách ngày của `storeId` đã sắp xếp tăng dần theo `date` | Đã cài đặt |
| **T05** | `int binarySearchDay(const vector<DayRecord>& days, const string& targetDate, int left, int right)` | Danh sách ngày đã sắp xếp, ngày cần tìm, biên `[left, right]` | Vị trí `mid` tìm thấy hoặc `-1` *(hàm đệ quy)* | Đã cài đặt |
| **T05** | `int findDay(const vector<DayRecord>& days, const string& targetDate)` | Danh sách ngày của cửa hàng & ngày cần tìm | Gọi `binarySearchDay`, trả về chỉ số ngày hoặc `-1` | Đã cài đặt |
| **T06** | `string formatRate(double value)` | Giá trị phần trăm (`double`) | Chuỗi làm tròn 2 chữ số thập phân (ví dụ `"15.00"`) | Đã cài đặt |
| **T06** | `bool checkInventory(const DayRecord& d, Alert& alert)` | Bản ghi ngày `d` & tham chiếu `alert` | `true` nếu `stockout_products > 3` (`HIGH`, `severity = 3`) | Đã cài đặt |
| **T06** | `bool checkConversion(const DayRecord& d, Alert& alert)` | Bản ghi ngày `d` & tham chiếu `alert` | `true` nếu `visitors > 0` và `conversion < 20.0%` (`HIGH`, `severity = 3`) | Đã cài đặt |
| **T06** | `bool checkTarget(const DayRecord& d, Alert& alert)` | Bản ghi ngày `d` & tham chiếu `alert` | `true` nếu `target_revenue > 0` và `target < 80.0%` (`MEDIUM`, `severity = 2`) | Đã cài đặt |
| **T06** | `void sortAlerts(vector<Alert>& alerts)` | Danh sách cảnh báo tham chiếu | Sắp xếp tại chỗ giảm dần theo `severity` bằng Bubble Sort ổn định | Đã cài đặt |
| **T06** | `vector<Alert> evaluateDay(const DayRecord& d)` | Bản ghi 1 ngày `d` | `vector<Alert>` sau khi kiểm tra đủ 3 luật và sắp xếp ổn định | Đã cài đặt |
| **T07** | `int previousDay(const vector<DayRecord>& days, int idx)` | Danh sách ngày của cửa hàng & vị trí `idx` | Chỉ số `idx - 1` của ngày có dữ liệu liền trước, hoặc `-1` nếu không có | Đã cài đặt |
| **T07** | `void computeKPI(const DayRecord& d, double& conversion, bool& hasConversion, double& target)` | Bản ghi ngày `d` | Tính `conversion` (%), cờ `hasConversion` (`visitors > 0`), và `target` (%) | Đã cài đặt |
| **T08** | `void printReport(const vector<DayRecord>& days, int idx)` *(dự kiến)* | Danh sách ngày của cửa hàng & chỉ số ngày chọn | In `DAILY STORE REPORT`, `ALERTS` và `RECOMMENDED ACTIONS` (`PENDING`) | Dự kiến |
| **T09** | `void printTrend(const vector<DayRecord>& days)` *(dự kiến)* | Danh sách ngày của cửa hàng | In bảng xu hướng `TREND` theo thời gian cho mọi ngày hợp lệ | Dự kiến |
| **T09** | `void printSummary(const vector<DayRecord>& days)` *(dự kiến)* | Danh sách ngày của cửa hàng | In khối tổng kết `SUMMARY` (tổng doanh thu, ngày tốt/xấu nhất, đếm cảnh báo) | Dự kiến |
| **T10** | `int main(int argc, char* argv[])` *(dự kiến hoàn thiện)* | Tham số dòng lệnh CLI | Kiểm tra đối số, điều phối toàn bộ luồng thực thi từ `T04` → `T09` | Khung sườn |

---

## 3. Cấu trúc dữ liệu (`struct DayRecord` & `struct Alert`)

Chương trình tổ chức dữ liệu hoàn toàn bằng `struct` và `vector` chuẩn của C++ (không sử dụng `class` hay cấp phát con trỏ động).

### 3.1. Bảng cấu trúc `struct DayRecord` (Bản ghi hoạt động cửa hàng theo ngày)

Mỗi phần tử `DayRecord` biểu diễn một dòng hợp lệ từ tệp `daily_store.csv`:

| Trường (Field) | Kiểu C++ | Định dạng / Đơn vị | Ràng buộc hợp lệ (tại `T04`) | Ý nghĩa & Lý do chọn kiểu |
| :--- | :--- | :--- | :--- | :--- |
| `date` | `string` | Chuỗi `YYYY-MM-DD` (10 ký tự) | Đúng khuôn dạng ISO, tháng `01..12`, ngày `01..31` | Cho phép so sánh thứ tự thời gian trực tiếp bằng phép toán chuỗi `<`, `>`, `==` |
| `store_id` | `string` | Chuỗi mã cửa hàng (vd: `"S001"`) | Không được rỗng | Định danh cửa hàng để lọc riêng chuỗi ngày bằng `filterByStore()` |
| `visitors` | `int` | Lượt khách | Số nguyên `>= 0` | Số khách ghé cửa hàng trong ngày (`visitors == 0` nghĩa là cửa hàng đóng cửa) |
| `orders` | `int` | Đơn hàng | Số nguyên `>= 0` | Số đơn hàng thanh toán thành công trong ngày |
| `revenue` | `long long` | VND | Số nguyên `>= 0` | Doanh thu thực tế; dùng `long long` (64-bit) để tránh tràn số `int` 32-bit khi cộng dồn hàng trăm triệu/tỷ VND |
| `target_revenue` | `long long` | VND | Số nguyên **`> 0`** | Doanh thu mục tiêu ngày; bắt buộc dương để luôn chia an toàn khi tính `target achievement` |
| `stockout_products` | `int` | Số mã hàng (SKU) | Số nguyên `>= 0` | Số sản phẩm bị hết hàng trên kệ trong ngày (xét ngưỡng `> 3`) |

### 3.2. Bảng cấu trúc `struct Alert` (Cảnh báo vận hành & Hành động đề xuất)

Mỗi phần tử `Alert` biểu diễn một cảnh báo phát sinh trong ngày do hàm lõi `evaluateDay()` sinh ra:

| Trường (Field) | Kiểu C++ | Miền giá trị | Ý nghĩa trong xử lý & hiển thị |
| :--- | :--- | :--- | :--- |
| `severity` | `int` | `3` (`HIGH`), `2` (`MEDIUM`) | Mức độ nghiêm trọng dạng số nguyên để `sortAlerts()` so sánh trực tiếp (`3 > 2`) |
| `type` | `string` | `"Inventory Issue"`, `"Low Conversion"`, `"Sales Below Target"` | Tên loại cảnh báo hiển thị trong mục `ALERTS` |
| `detail` | `string` | Chuỗi mô tả kèm số liệu thực tế & ngưỡng | Giải thích cụ thể lý do vi phạm (vd: `"5 products out of stock"`, `"15.00% < threshold 20%"`, `"71.00% < threshold 80%"`) |
| `action` | `string` | `"Check and restock shelves"`, `"Review customer engagement"`, `"Add staff support"` | Hành động khắc phục đề xuất, luôn in kèm trạng thái chờ duyệt `[PENDING]` ở mục `RECOMMENDED ACTIONS` |

---

## 4. Dữ liệu vào/ra, Xử lý biên & Ranh giới hệ thống

### 4.1. Đặc tả dữ liệu vào (Inputs)
- **Cú pháp dòng lệnh:**
  ```bash
  ./bin/p6 <thư_mục_dữ_liệu> [store_id] [date]
  ```
  - `<thư_mục_dữ_liệu>` *(bắt buộc)*: đường dẫn tới thư mục chứa `daily_store.csv` (ví dụ: `data/sample`, `data/full`, `data/edge/empty`, `data/edge/dirty`).
  - `[store_id]` *(tùy chọn)*: mặc định là `"S001"` nếu người dùng không truyền.
  - `[date]` *(tùy chọn)*: mặc định lấy ngày mới nhất có dữ liệu hợp lệ của cửa hàng đó (`days.back().date` sau khi đã sắp xếp tăng dần).
- **Tệp dữ liệu đọc duy nhất:** `<thư_mục_dữ_liệu>/daily_store.csv` gồm 7 cột:
  `date,store_id,visitors,orders,revenue,target_revenue,stockout_products`.
- **Cơ chế lọc dữ liệu bẩn (`loadDailyStore` – `T04`):**
  - Bỏ qua dòng tiêu đề (dòng 1) và các dòng trống, tự động cắt ký tự `\r` cuối dòng (tương thích CRLF/LF giữa Windows và Linux/macOS).
  - Các dòng thiếu/thừa cột (`!= 7`), rỗng `date`/`store_id`, sai định dạng ngày, chứa dấu âm/ký tự lạ hoặc `target_revenue <= 0` đều bị loại bỏ và ghi cảnh báo kèm số dòng (`Warning at line X: ...`) ra luồng lỗi chuẩn `cerr`.

### 4.2. Đặc tả dữ liệu ra (Outputs)
- **Luồng chuẩn `stdout`:**
  1. `DAILY STORE REPORT`: Thông tin cửa hàng, ngày được chọn, `visitors`, `orders`, `revenue`, `target_revenue`, `stockout_products`, tỷ lệ `Conversion` (`%` hoặc `n/a`), tỷ lệ `Target achievement` (`%`) và mức chênh lệch tăng/giảm (điểm `%`) so với ngày có dữ liệu liền trước.
  2. `ALERTS`: Danh sách cảnh báo của ngày được chọn đã sắp xếp `HIGH` trước `MEDIUM` (hoặc thông báo không có cảnh báo nếu ngày đó đạt chuẩn).
  3. `RECOMMENDED ACTIONS`: Danh sách hành động đề xuất tương ứng từ các cảnh báo, gắn nhãn trạng thái `PENDING`.
  4. `TREND`: Bảng xu hướng theo chuỗi thời gian của mọi ngày hợp lệ thuộc cửa hàng đang xét.
  5. `SUMMARY`: Thống kê tổng hợp trên toàn bộ chuỗi ngày của cửa hàng (tổng số ngày, tổng doanh thu, ngày doanh thu cao nhất, ngày conversion thấp nhất trong các ngày mở cửa, tổng số cảnh báo).
- **Luồng lỗi `stderr` (`cerr`):** In thông báo lỗi mở tệp, cảnh báo dòng CSV không hợp lệ, hoặc thông báo khi cửa hàng không có dữ liệu / không tìm thấy ngày yêu cầu.

### 4.3. Quy tắc xử lý các trường hợp biên (Edge Cases)
- **Cửa hàng đóng cửa (`visitors == 0`):** `computeKPI()` đặt `hasConversion = false` (khi in hiển thị `n/a`, không chia cho `0`); `checkConversion()` dừng ngay trả về `false` (không sinh cảnh báo `Low Conversion`); không đưa ngày đó vào thống kê ngày có conversion thấp nhất; nếu ngày đang xét hoặc ngày liền trước có `visitors == 0` thì độ lệch conversion so với ngày trước cũng là `n/a`.
- **Biên ngưỡng cảnh báo chính xác:**
  - `stockout_products == 3` → **không** cảnh báo (chỉ cảnh báo khi `> 3`).
  - `conversion == 20.0%` → **không** cảnh báo (chỉ cảnh báo khi `< 20.0%`).
  - `target == 80.0%` → **không** cảnh báo (chỉ cảnh báo khi `< 80.0%`).
- **Tệp rỗng hoặc toàn dòng lỗi (`data/edge/empty`):** `loadDailyStore()` trả về `vector` rỗng, chương trình thông báo không có dữ liệu cho cửa hàng và kết thúc an toàn, không truy cập ngoài phạm vi mảng.

### 4.4. Ranh giới hệ thống (System Boundaries – Project KHÔNG làm gì)
1. **Không tự động phê duyệt hành động (`APPROVED`):** Hệ thống chỉ đóng vai trò hỗ trợ quyết định (Decision Support), mọi hành động sinh ra đều giữ trạng thái `PENDING`.
2. **Không tính toán số lượng hàng cần nhập bổ sung:** Chỉ phát hiện số mặt hàng hết kệ (`stockout_products > 3`) từ `daily_store.csv`, không đọc thêm các tệp khác trong thư mục dữ liệu (`inventory.csv`, `products.csv`, `transactions.csv`, `sales_history.csv`, v.v.).
3. **Không ghi đè dữ liệu gốc:** Chương trình chỉ mở tệp ở chế độ đọc (`ifstream`), tuyệt đối không sửa đổi bất kỳ tệp nào trong `data/`.
4. **Giới hạn kỹ thuật môn học:** Không dùng `class`, con trỏ, thư viện sắp xếp/tìm kiếm có sẵn (`std::sort`, `std::stable_sort`, `std::binary_search`).

---

## 5. Phân tích thuật toán cốt lõi (Bubble Sort & Recursive Binary Search)

### 5.1. Thuật toán Bubble Sort (Sắp xếp nổi bọt tự cài đặt)

Hệ thống sử dụng thuật toán Bubble Sort tại hai vị trí với mục đích rõ ràng:

1. **Sắp xếp chuỗi ngày tăng dần trong `filterByStore()` (`T05`):**
   - **Tiêu chí so sánh:** Hoán đổi hai phần tử kề nhau khi `storeDays[j].date > storeDays[j + 1].date`. Vì chuỗi ngày có định dạng chuẩn `YYYY-MM-DD`, thứ tự từ điển (lexicographical order) trùng khớp hoàn toàn với thứ tự thời gian thực.
   - **Vai trò:** Đảm bảo mảng `days` luôn tăng dần nghiêm ngặt trước khi gọi tìm kiếm nhị phân `findDay()`, tìm ngày liền trước `previousDay(days, idx)` và in bảng `TREND`.
   - **Độ phức tạp:** Thời gian $O(n^2)$ ở trường hợp xấu nhất và trung bình (với $n$ là số ngày hợp lệ của một cửa hàng, thực tế khoảng 30–365 ngày nên chạy tức thời), bộ nhớ phụ $O(1)$ (sắp xếp tại chỗ).

2. **Sắp xếp ổn định danh sách cảnh báo trong `sortAlerts()` (`T06`):**
   - **Tiêu chí so sánh:** Duyệt hai vòng lặp lồng nhau và chỉ hoán đổi khi phần tử đứng trước có mức ưu tiên **nhỏ hơn ngặt** phần tử đứng sau:
     ```cpp
     if (alerts[j].severity < alerts[j + 1].severity) {
         Alert temp = alerts[j];
         alerts[j] = alerts[j + 1];
         alerts[j + 1] = temp;
     }
     ```
   - **Bảo toàn tính ổn định (Stability):** Nhờ dùng phép so sánh ngặt `<` thay vì `<=`, hai cảnh báo có cùng mức độ nghiêm trọng (ví dụ Luật 1 `Inventory Issue` và Luật 2 `Low Conversion` cùng có `severity == 3` – `HIGH`) **không bao giờ bị đổi chỗ cho nhau**, giữ nguyên thứ tự kiểm tra luật `Luật 1 → Luật 2 → Luật 3` đúng theo đặc tả đề bài.
   - **Độ phức tạp:** Với tối đa $k \le 3$ cảnh báo trong một ngày, vòng lặp thực hiện tối đa $\frac{3 \times 2}{2} = 3$ phép so sánh (thời gian thực tế $O(1)$, không gian phụ $O(1)$).

### 5.2. Thuật toán Tìm kiếm nhị phân đệ quy (`binarySearchDay` & `findDay` – `T05`)

Để truy vấn nhanh một ngày `targetDate` bất kỳ do người dùng truyền qua dòng lệnh trên danh sách `days` đã được `filterByStore()` sắp xếp tăng dần, chương trình cài đặt hàm đệ quy `binarySearchDay`:

```cpp
int binarySearchDay(const vector<DayRecord>& days, const string& targetDate, int left, int right) {
    if (left > right) {
        return -1;
    }
    int mid = left + (right - left) / 2;
    if (days[mid].date == targetDate) {
        return mid;
    }
    if (days[mid].date < targetDate) {
        return binarySearchDay(days, targetDate, mid + 1, right);
    }
    return binarySearchDay(days, targetDate, left, mid - 1);
}
```

- **Điều kiện tiên quyết:** Vector `days` chỉ chứa các bản ghi của 1 cửa hàng đã sắp xếp tăng dần theo `date`, mỗi ngày xuất hiện tối đa 1 lần.
- **Hai điều kiện cơ sở (Base cases):**
  1. `left > right`: Không gian tìm kiếm rỗng (bao gồm cả trường hợp `days` rỗng ban đầu khi `left = 0, right = -1` hoặc ngày cần tìm không tồn tại) → dừng đệ quy và trả về `-1`.
  2. `days[mid].date == targetDate`: Tìm thấy ngày khớp chính xác tại chỉ số giữa `mid = left + (right - left) / 2` → trả về `mid`.
- **Bước thu hẹp đệ quy (Recursive step):**
  - Nếu `days[mid].date < targetDate`: Ngày cần tìm nằm ở nửa sau → gọi đệ quy trên đoạn `[mid + 1, right]`.
  - Nếu `days[mid].date > targetDate`: Ngày cần tìm nằm ở nửa trước → gọi đệ quy trên đoạn `[left, mid - 1]`.
- **Độ phức tạp:** Mỗi lời gọi đệ quy chia đôi kích thước đoạn tìm kiếm, do đó độ phức tạp thời gian là $O(\log n)$ và độ phức tạp không gian ngăn xếp đệ quy (call stack) là $O(\log n)$ với $n$ là số ngày của cửa hàng.
