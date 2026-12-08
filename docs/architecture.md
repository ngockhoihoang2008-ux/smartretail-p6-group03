# Kiến trúc Hệ thống – SmartRetail Đề P6: Store Intelligence & Alert Engine (Nhóm 03)

- **Task:** `T12` – Tài liệu kiến trúc tổng thể, sơ đồ hàm & thuật toán *(Bản hoàn thiện đồng bộ với mã nguồn cuối)*
- **Người thực hiện:** Nguyễn Quốc Bảo (`lngqb-1107`)
- **Reviewer:** Hoàng Ngọc Khôi (`ngockhoihoang2008-ux`)
- **Mã nguồn chính:** [`src/main.cpp`](../src/main.cpp)

---

## 1. Luồng xử lý tổng thể & Danh mục Flowchart

### 1.1. Sơ đồ luồng xử lý tổng thể (End-to-End Pipeline)

Chương trình hoạt động theo mô hình đường ống tuần tự (sequential pipeline) gồm 6 bước rõ ràng từ đọc tham số dòng lệnh, nạp & lọc dữ liệu CSV, truy vấn cửa hàng/ngày, tính toán KPI & đánh giá cảnh báo cho tới kết xuất báo cáo:

![Sơ đồ luồng xử lý tổng thể](images/T12-overall-flow.drawio.png)

**Tóm tắt các bước thực thi tuần tự:**
1. **Nhận tham số CLI (`T10` & `T14`):** Đọc `<data_dir> [store_id] [date]` cùng tùy chọn `--decide <số_thứ_tự> APPROVED|REJECTED <người_duyệt>` (mặc định `store_id = "S001"`, `date` = ngày mới nhất của cửa hàng; thiếu `<data_dir>` hoặc sai tham số `--decide` thì in hướng dẫn/lỗi ra `cerr` và trả về `1`).
2. **Nạp & lọc dòng lỗi CSV (`T04`):** `loadDailyStore(dataDir)` đọc `<dataDir>/daily_store.csv`, bỏ qua dòng sai và ghi cảnh báo kèm số dòng ra `cerr`. Nếu không mở được tệp hoặc `records.empty()` thì báo lỗi ra `cerr` và trả về `1`.
3. **Lọc cửa hàng & sắp xếp ngày (`T05`):** `filterByStore(records, storeId)` trích xuất dữ liệu của cửa hàng và sắp xếp tăng dần theo `date` bằng Bubble Sort. Nếu `days.empty()` thì báo lỗi ra `cerr` và trả về `1`.
4. **Xác định ngày cần báo cáo (`T05`):** Lấy phần tử cuối `days.size() - 1` (nếu không truyền `date`) hoặc tìm kiếm nhị phân đệ quy `findDay(days, targetDate)`. Nếu trả về `-1` thì báo lỗi ra `cerr` và trả về `1`.
5. **Đọc & ghi nhận phê duyệt mở rộng (`T14`):** `loadApprovals("approvals.csv")` nạp lịch sử phê duyệt trước đó. Nếu có cờ `--decide`, chương trình gọi `evaluateDay(days[idx])`, tạo khóa bằng `makeActionKey()`, kiểm tra số thứ tự hành động hợp lệ rồi gọi `appendApproval()` ghi nối vào `approvals.csv` trước khi in báo cáo.
6. **Tính KPI, đánh giá cảnh báo & kết xuất báo cáo (`T06`, `T07`, `T08`, `T09`):** `printReport(days, idx, approvals)` sử dụng `previousDay()`, `computeKPI()`, `evaluateDay()`, `makeActionKey()` và `findApproval()` để in `DAILY STORE REPORT`, `ALERTS` và `RECOMMENDED ACTIONS` (hiển thị trạng thái `PENDING` hoặc `APPROVED/REJECTED (by <approver>)`); sau đó `printTrend(days)` và `printSummary(days)` duyệt toàn bộ chuỗi ngày để in bảng `TREND` và khối `SUMMARY`.

### 1.2. Danh mục tài liệu Flowchart & Pseudocode chi tiết

Toàn bộ sơ đồ khối (`.drawio.png`) và mã giả của các mô-đun trong chương trình được lưu trữ tại thư mục `docs/flowcharts/`:

| Mã Task | Mô-đun / Các hàm chính | Người phụ trách | Tài liệu Flowchart & Pseudocode | Trạng thái |
| :--- | :--- | :--- | :--- | :--- |
| **T03** | `struct DayRecord`, `struct Alert`, `createDayRecord()`, `createAlert()` | Hiền | [`flowcharts/T03-structs.md`](flowcharts/T03-structs.md) | Đã merge (`#15`, `#23`, `#25`, `#27`, `#31`) |
| **T04** | `loadDailyStore()`, `splitBycomma()`, `parseNonNegativeLong()`, `isValidDate()` | Khôi | [`flowcharts/T04-loadDailyStore.md`](flowcharts/T04-loadDailyStore.md) | Đã merge (`#5`, `#11`) |
| **T05** | `filterByStore()`, `findDay()`, `binarySearchDay()` | Khôi | [`flowcharts/T05-filter-findDay.md`](flowcharts/T05-filter-findDay.md) | Đã merge (`#12`) |
| **T06** | **Hàm lõi:** `evaluateDay()`, `checkInventory()`, `checkConversion()`, `checkTarget()`, `sortAlerts()`, `formatRate()` | Bảo | [`flowcharts/T06-alerts.md`](flowcharts/T06-alerts.md) | Đã merge (`#7`) |
| **T07** | `previousDay()`, `computeKPI()` | Long | [`flowcharts/T07-previousDay-computeKPI.md`](flowcharts/T07-previousDay-computeKPI.md) | Đã merge (`#4`, `#13`, `#14`) |
| **T08** | `printReport()`, `printChange()` (`DAILY STORE REPORT`, `ALERTS`, `RECOMMENDED ACTIONS`) | Long | [`flowcharts/T08-printReport.md`](flowcharts/T08-printReport.md) | Đã merge (`#32`) |
| **T09** | `printTrend()`, `printSummary()`, `buildAlertCode()`, `hasHighAlert()` (`TREND`, `SUMMARY`) | Bảo | [`flowcharts/T09-trend-summary.md`](flowcharts/T09-trend-summary.md) | Đã merge (`#34`) |
| **T10** | `main(int argc, char* argv[])` – Điều phối tham số CLI & ghép luồng chính | Khôi | [`flowcharts/T10-main.md`](flowcharts/T10-main.md) | Đã merge (`#35`) |
| **T14** | **Mở rộng `--decide`:** `struct ApprovalRecord`, `makeActionKey()`, `loadApprovals()`, `findApproval()`, `appendApproval()` | Khôi | [`flowcharts/T14-decide.md`](flowcharts/T14-decide.md) | Đã merge (`#38`) |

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

## 2. Sơ đồ cây gọi hàm hoàn chỉnh (Function Call Hierarchy)

### 2.1. Sơ đồ phân rã hàm từ `main()`

![Sơ đồ cây gọi hàm hoàn chỉnh](images/T12-call-tree.drawio.png)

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
├── loadApprovals(approvalsPath) [T14]
├── [--decide] xử lý phê duyệt thủ công [T14]
│   ├── evaluateDay(days[idx]) [T06]
│   ├── makeActionKey(date, storeId, type) [T14]
│   └── appendApproval(approvalsPath, rec) [T14]
├── printReport(days, idx, approvals) [T08]
│   ├── previousDay(days, idx) [T07]
│   ├── computeKPI(d, conversion, hasConversion, target) [T07]
│   ├── printChange(current, previous) [T08]
│   ├── makeActionKey(date, storeId, type) [T14]
│   ├── findApproval(approvals, key) [T14]
│   └── evaluateDay(d) [T06]
│       ├── checkInventory(d, alert)
│       ├── checkConversion(d, alert)
│       │   └── formatRate(value)
│       ├── checkTarget(d, alert)
│       │   └── formatRate(value)
│       └── sortAlerts(alerts)  [Bubble Sort ổn định]
├── printTrend(days) [T09]
│   ├── computeKPI(d, conversion, hasConversion, target) [T07]
│   ├── evaluateDay(d) [T06]
│   ├── buildAlertCode(alerts) [T09]
│   └── formatRate(value) [T06]
└── printSummary(days) [T09]
    ├── computeKPI(d, conversion, hasConversion, target) [T07]
    ├── evaluateDay(d) [T06]
    └── hasHighAlert(alerts) [T09]

Hàm khởi tạo cấu trúc dữ liệu [T03]:
├── createDayRecord(date, store_id, visitors, orders, revenue, target_revenue, stockout_products)
└── createAlert(severity, type, detail, action)
```

### 2.2. Bảng đặc tả chữ ký hàm trong [`src/main.cpp`](../src/main.cpp)

| Task | Chữ ký hàm | Đầu vào chính | Đầu ra / Tác dụng | Trạng thái |
| :--- | :--- | :--- | :--- | :--- |
| **T03** | `DayRecord createDayRecord(const string& date, const string& store_id, int visitors, int orders, long long revenue, long long target_revenue, int stockout_products)` | 7 trường dữ liệu của 1 ngày | Khởi tạo và trả về bản ghi `DayRecord` hoàn chỉnh | Đã cài đặt |
| **T03** | `Alert createAlert(int severity, const string& type, const string& detail, const string& action)` | 4 trường thông tin cảnh báo | Khởi tạo và trả về đối tượng `Alert` | Đã cài đặt |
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
| **T08** | `void printChange(double current, double previous)` | Chỉ số KPI hiện tại & ngày trước | In `(previous X%, up/down Y pts)` hoặc `no change` tính trên giá trị đã làm tròn 2 chữ số | Đã cài đặt |
| **T08** | `void printReport(const vector<DayRecord>& days, int idx, const vector<ApprovalRecord>& approvals = vector<ApprovalRecord>())` | Danh sách ngày, chỉ số ngày chọn & danh sách phê duyệt | In `DAILY STORE REPORT`, `ALERTS` và `RECOMMENDED ACTIONS` (`PENDING` hoặc trạng thái từ `approvals.csv`) | Đã cài đặt |
| **T09** | `string buildAlertCode(const vector<Alert>& alerts)` | Danh sách cảnh báo của 1 ngày | Chuỗi chữ cái đầu mức cảnh báo (`"HHM"`, `"HM"`, hoặc `"-"`) | Đã cài đặt |
| **T09** | `bool hasHighAlert(const vector<Alert>& alerts)` | Danh sách cảnh báo của 1 ngày | `true` nếu có ít nhất 1 cảnh báo mức `HIGH` (`severity == 3`) | Đã cài đặt |
| **T09** | `void printTrend(const vector<DayRecord>& days)` | Danh sách ngày của cửa hàng | In bảng xu hướng `TREND` (`Date`, `Conv`, `Target`, `Stockout`, `Alerts`) cho mọi ngày hợp lệ | Đã cài đặt |
| **T09** | `void printSummary(const vector<DayRecord>& days)` | Danh sách ngày của cửa hàng | In khối tổng kết `SUMMARY`: `Days with HIGH alerts`, `Lowest conversion` (bỏ qua `n/a`), `Longest alert streak` | Đã cài đặt |
| **T10** | `int main(int argc, char* argv[])` | Tham số dòng lệnh CLI | Kiểm tra đối số (gồm `--decide`), điều phối toàn bộ luồng thực thi từ `T04` → `T14` | Đã cài đặt |
| **T14** | `string makeActionKey(const string& date, const string& storeId, const string& alertType)` | Ngày, mã cửa hàng & loại cảnh báo | Tạo khóa duy nhất dạng `"YYYY-MM-DD\|S001\|Inventory Issue"` | Đã cài đặt |
| **T14** | `vector<ApprovalRecord> loadApprovals(const string& filePath)` | Đường dẫn tệp `approvals.csv` | Đọc lịch sử phê duyệt hợp lệ (bỏ qua header & dòng sai) | Đã cài đặt |
| **T14** | `int findApproval(const vector<ApprovalRecord>& approvals, const string& actionKey)` | Danh sách phê duyệt & khóa hành động | Tìm bản ghi mới nhất khớp `actionKey` (duyệt ngược từ cuối về đầu) | Đã cài đặt |
| **T14** | `bool appendApproval(const string& filePath, const ApprovalRecord& rec)` | Đường dẫn `approvals.csv` & bản ghi mới | Ghi nối quyết định `APPROVED`/`REJECTED` (kèm header nếu tệp rỗng) | Đã cài đặt |

---

## 3. Cấu trúc dữ liệu (`struct DayRecord`, `struct Alert` & `struct ApprovalRecord`)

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
| `action` | `string` | `"Check and restock shelves"`, `"Review customer engagement"`, `"Add staff support"` | Hành động khắc phục đề xuất, mặc định in kèm trạng thái chờ duyệt `PENDING` (hoặc trạng thái đã được người dùng quyết định qua `--decide`) ở mục `RECOMMENDED ACTIONS` |

### 3.3. Bảng cấu trúc `struct ApprovalRecord` (Bản ghi phê duyệt hành động – `T14`)

Mỗi phần tử `ApprovalRecord` lưu quyết định tường minh của quản lý từ tệp `approvals.csv`:

| Trường (Field) | Kiểu C++ | Định dạng / Miền giá trị | Ý nghĩa trong xử lý & lưu trữ |
| :--- | :--- | :--- | :--- |
| `action_key` | `string` | `"YYYY-MM-DD\|store_id\|alert_type"` | Khóa định danh duy nhất cho 1 hành động của cửa hàng trong 1 ngày |
| `decision` | `string` | `"APPROVED"` hoặc `"REJECTED"` | Quyết định phê duyệt do quản lý nhập tường minh qua `--decide` |
| `decided_by` | `string` | Chuỗi tên người duyệt (không chứa `,` và không rỗng) | Tên quản lý thực hiện quyết định để hiển thị ở lần chạy sau |

---

## 4. Dữ liệu vào/ra, Xử lý biên & Ranh giới hệ thống

### 4.1. Đặc tả dữ liệu vào (Inputs)
- **Cú pháp dòng lệnh:**
  ```bash
  ./bin/p6 <thư_mục_dữ_liệu> [store_id] [date] [--decide <số_thứ_tự> APPROVED|REJECTED <người_duyệt>]
  ```
  - `<thư_mục_dữ_liệu>` *(bắt buộc)*: đường dẫn tới thư mục chứa `daily_store.csv` (ví dụ: `data/sample`, `data/full`, `data/edge/empty`, `data/edge/dirty`).
  - `[store_id]` *(tùy chọn)*: mặc định là `"S001"` nếu người dùng không truyền.
  - `[date]` *(tùy chọn)*: mặc định lấy ngày mới nhất có dữ liệu hợp lệ của cửa hàng đó (`days[days.size() - 1]` sau khi đã sắp xếp tăng dần).
  - `[--decide <số_thứ_tự> APPROVED|REJECTED <người_duyệt>]` *(tùy chọn mở rộng – `T14`)*: ghi nhận quyết định thủ công của quản lý cho hành động thứ `<số_thứ_tự>` của ngày đang chọn.
- **Tệp dữ liệu đầu vào chính:** `<thư_mục_dữ_liệu>/daily_store.csv` gồm 7 cột:
  `date,store_id,visitors,orders,revenue,target_revenue,stockout_products`.
- **Tệp trạng thái phê duyệt (`T14`):** `approvals.csv` tại thư mục làm việc (nếu tồn tại) gồm 3 cột `action_key,decision,decided_by`.
- **Cơ chế lọc dữ liệu bẩn (`loadDailyStore` – `T04`):**
  - Bỏ qua dòng tiêu đề (dòng 1) và các dòng trống, tự động cắt ký tự `\r` cuối dòng (tương thích CRLF/LF giữa Windows và Linux/macOS).
  - Các dòng thiếu/thừa cột (`!= 7`), rỗng `date`/`store_id`, sai định dạng ngày, chứa dấu âm/ký tự lạ hoặc `target_revenue <= 0` đều bị loại bỏ và ghi cảnh báo kèm số dòng (`Warning at line X: ...`) ra luồng lỗi chuẩn `cerr`.

### 4.2. Đặc tả dữ liệu ra (Outputs)
- **Luồng chuẩn `stdout`:**
  1. `DAILY STORE REPORT`: Thông tin cửa hàng, ngày được chọn, `Visitors`, `Orders`, `Conversion Rate` (`%` hoặc `n/a`), `Revenue` (triệu VND), `Target Achievement` (`%`), `Stock-out Products`, ngày so sánh `Compared with` và mức chênh lệch tăng/giảm (điểm `%`) so với ngày có dữ liệu liền trước.
  2. `ALERTS`: Danh sách cảnh báo của ngày được chọn đã sắp xếp `HIGH` trước `MEDIUM` (hoặc `No alerts` nếu ngày đó đạt chuẩn).
  3. `RECOMMENDED ACTIONS`: Danh sách hành động đề xuất tương ứng từ các cảnh báo, mặc định gắn nhãn `PENDING` (hoặc hiển thị `APPROVED (by <người_duyệt>)` / `REJECTED (by <người_duyệt>)` nếu đã có quyết định trong `approvals.csv`), kèm dòng `Waiting for manager approval: N` đếm số hành động còn `PENDING`.
  4. `TREND`: Bảng xu hướng theo chuỗi thời gian của mọi ngày hợp lệ thuộc cửa hàng đang xét (`Date`, `Conv`, `Target`, `Stockout`, `Alerts`).
  5. `SUMMARY`: Thống kê tổng hợp trên toàn bộ chuỗi ngày của cửa hàng gồm 3 chỉ số: `Days with HIGH alerts` (số ngày có cảnh báo `HIGH` trên tổng số ngày), `Lowest conversion` (ngày có conversion thấp nhất, bỏ qua các ngày đóng cửa `n/a`), và `Longest alert streak` (chuỗi dài nhất các ngày có dữ liệu liên tiếp mà ngày nào cũng có cảnh báo, ưu tiên chuỗi xuất hiện trước khi bằng nhau).
- **Tệp ghi ra (`T14`):** Khi chạy với tham số `--decide`, chương trình ghi nối 1 dòng quyết định vào tệp `approvals.csv` (tạo mới kèm header nếu chưa có) để các lần chạy sau đọc lại và hiển thị trạng thái đã duyệt.
- **Luồng lỗi `stderr` (`cerr`):** In hướng dẫn sử dụng khi thiếu/sai đối số, thông báo lỗi mở tệp, cảnh báo dòng không hợp lệ (`daily_store.csv` hoặc `approvals.csv`), lỗi số thứ tự `--decide` ngoài phạm vi, hoặc thông báo khi cửa hàng không có dữ liệu / không tìm thấy ngày yêu cầu.

### 4.3. Quy tắc xử lý các trường hợp biên (Edge Cases)
- **Cửa hàng đóng cửa (`visitors == 0`):** `computeKPI()` đặt `hasConversion = false` (khi in hiển thị `n/a`, không chia cho `0`); `checkConversion()` dừng ngay trả về `false` (không sinh cảnh báo `Low Conversion`); `printSummary()` không đưa ngày đó vào thống kê `Lowest conversion`; trong `printReport()`, nếu ngày đang xét hoặc ngày liền trước có `visitors == 0` thì không tính chênh lệch `pts` cho conversion.
- **Biên ngưỡng cảnh báo chính xác:**
  - `stockout_products == 3` → **không** cảnh báo (chỉ cảnh báo khi `> 3`).
  - `conversion == 20.0%` → **không** cảnh báo (chỉ cảnh báo khi `< 20.0%`).
  - `target == 80.0%` → **không** cảnh báo (chỉ cảnh báo khi `< 80.0%`).
- **Tệp rỗng hoặc toàn dòng lỗi (`data/edge/empty`):** `loadDailyStore()` trả về `vector` rỗng, `main()` in thông báo lỗi rõ ràng ra `cerr` và kết thúc an toàn với mã thoát `1`, không truy cập ngoài phạm vi mảng.

### 4.4. Ranh giới hệ thống (System Boundaries – Project KHÔNG làm gì)
1. **Không tự động phê duyệt hành động (`APPROVED`):** Hệ thống chỉ đóng vai trò hỗ trợ quyết định (Decision Support), mọi hành động sinh ra mặc định giữ trạng thái `PENDING`. Quyết định `APPROVED`/`REJECTED` chỉ được ghi nhận vào `approvals.csv` khi con người (quản lý) chủ động truyền tham số `--decide`.
2. **Không tính toán số lượng hàng cần nhập bổ sung:** Chỉ phát hiện số mặt hàng hết kệ (`stockout_products > 3`) từ `daily_store.csv`, không đọc thêm các tệp khác trong thư mục dữ liệu (`inventory.csv`, `products.csv`, `transactions.csv`, `sales_history.csv`, v.v.).
3. **Không ghi đè dữ liệu gốc:** Chương trình chỉ mở các tệp trong `data/` ở chế độ đọc (`ifstream`), tuyệt đối không chỉnh sửa bất kỳ tệp nào trong `data/`.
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
