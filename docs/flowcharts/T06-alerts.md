# T06 – Kiểm tra 3 luật cảnh báo, đánh giá ngày & Bubble Sort ổn định

- **Người làm:** Nguyễn Quốc Bảo (`lngqb-1107`)
- **Reviewer:** Hoàng Ngọc Khôi (`ngockhoihoang2008-ux`)
- **File code:** `src/main.cpp` (đoạn `// === T06: Alert Rules & Stable Bubble Sort ===`)

## 1. Mô tả

### Cấu trúc dữ liệu `Alert`
- `severity` (`int`): mức độ nghiêm trọng (`3` = `HIGH`, `2` = `MEDIUM`).
- `type` (`string`): tên loại cảnh báo (`Inventory Issue`, `Low Conversion`, `Sales Below Target`).
- `detail` (`string`): mô tả chi tiết chỉ số vi phạm so với ngưỡng.
- `action` (`string`): hành động đề xuất tương ứng (trạng thái chờ duyệt `PENDING` khi in báo cáo).

### Danh sách hàm

| Hàm | Đầu vào | Đầu ra | Ý nghĩa |
| :--- | :--- | :--- | :--- |
| `formatRate(value)` | `value` (`double`): tỷ lệ % | Chuỗi làm tròn 2 chữ số thập phân (`fixed` + `setprecision(2)`) | Định dạng tỷ lệ % trong `detail` của cảnh báo |
| `checkInventory(d, alert)` | `d` (`const DayRecord&`), `alert` (`Alert&`) | `true` nếu `d.stockout_products > 3`, ngược lại `false` | Luật 1 (`HIGH`): Cảnh báo hết hàng kệ |
| `checkConversion(d, alert)` | `d` (`const DayRecord&`), `alert` (`Alert&`) | `true` nếu `d.visitors > 0` và `conversion < 20.0%`, ngược lại `false` | Luật 2 (`HIGH`): Cảnh báo tỷ lệ chuyển đổi thấp |
| `checkTarget(d, alert)` | `d` (`const DayRecord&`), `alert` (`Alert&`) | `true` nếu `d.target_revenue > 0` và `target < 80.0%`, ngược lại `false` | Luật 3 (`MEDIUM`): Cảnh báo doanh thu dưới mục tiêu |
| `sortAlerts(alerts)` | `alerts` (`vector<Alert>&`) | Sắp xếp trực tiếp trên `alerts` theo `severity` giảm dần | Bubble sort ổn định: `HIGH` (`3`) trước `MEDIUM` (`2`), cùng mức giữ nguyên thứ tự luật |
| `evaluateDay(d)` | `d` (`const DayRecord&`) | `vector<Alert>` đã kiểm tra đủ 3 luật và sắp xếp | Hàm lõi sinh danh sách cảnh báo của 1 ngày |

---

## 2. Flowchart

### 2.1. Hàm lõi `evaluateDay(d)`

![Flowchart T06 evaluateDay](T06-evaluateDay.drawio.png)

### 2.2. Luật 1 – `checkInventory(d, alert)`

![Flowchart T06 checkInventory](T06-checkInventory.drawio.png)

### 2.3. Luật 2 – `checkConversion(d, alert)`

![Flowchart T06 checkConversion](T06-checkConversion.drawio.png)

### 2.4. Luật 3 – `checkTarget(d, alert)`

![Flowchart T06 checkTarget](T06-checkTarget.drawio.png)

### 2.5. Sắp xếp ổn định – `sortAlerts(alerts)`

![Flowchart T06 sortAlerts](T06-sortAlerts.drawio.png)

---

## 3. Pseudocode

```text
FUNCTION checkInventory(d, alert):
    IF d.stockout_products <= 3 THEN
        RETURN false
    alert.severity <- 3
    alert.type     <- "Inventory Issue"
    alert.detail   <- to_string(d.stockout_products) + " products out of stock"
    alert.action   <- "Check and restock shelves"
    RETURN true

FUNCTION checkConversion(d, alert):
    IF d.visitors <= 0 THEN
        RETURN false
    conversion <- d.orders * 100.0 / d.visitors
    IF conversion >= 20.0 THEN
        RETURN false
    alert.severity <- 3
    alert.type     <- "Low Conversion"
    alert.detail   <- formatRate(conversion) + "% < threshold 20%"
    alert.action   <- "Review customer engagement"
    RETURN true

FUNCTION checkTarget(d, alert):
    IF d.target_revenue <= 0 THEN
        RETURN false
    target <- d.revenue * 100.0 / d.target_revenue
    IF target >= 80.0 THEN
        RETURN false
    alert.severity <- 2
    alert.type     <- "Sales Below Target"
    alert.detail   <- formatRate(target) + "% < threshold 80%"
    alert.action   <- "Add staff support"
    RETURN true

FUNCTION sortAlerts(alerts):
    n <- alerts.size()
    FOR i <- 0 TO n - 2 DO
        FOR j <- 0 TO n - 2 - i DO
            IF alerts[j].severity < alerts[j + 1].severity THEN
                temp <- alerts[j]
                alerts[j] <- alerts[j + 1]
                alerts[j + 1] <- temp

FUNCTION evaluateDay(d):
    alerts <- empty vector<Alert>
    Alert alert
    IF checkInventory(d, alert) THEN
        alerts.push_back(alert)
    IF checkConversion(d, alert) THEN
        alerts.push_back(alert)
    IF checkTarget(d, alert) THEN
        alerts.push_back(alert)
    CALL sortAlerts(alerts)
    RETURN alerts
```

---

## 4. Lưu ý biên và bẫy dữ liệu đã xử lý

- **Biên ngưỡng chính xác (`TC02`):**
  - `stockout_products == 3` thỏa `<= 3` → trả về `false` (không cảnh báo).
  - `conversion == 20.0` thỏa `>= 20.0` → trả về `false` (không cảnh báo).
  - `target == 80.0` thỏa `>= 80.0` → trả về `false` (không cảnh báo).
- **Tránh chia cho 0 (`TC06`):** Khi `d.visitors <= 0` (cửa hàng đóng cửa), `checkConversion` dừng ngay và trả về `false`, không thực hiện phép chia và không sinh cảnh báo `Low Conversion`.
- **Tính ổn định của Bubble Sort (`TC07`):** Trong `sortAlerts`, điều kiện đổi chỗ dùng phép so sánh ngặt `alerts[j].severity < alerts[j + 1].severity` (không dùng `<=`), nên hai cảnh báo cùng mức `HIGH` (`severity == 3`) giữ nguyên thứ tự kiểm tra luật (Luật 1 `Inventory Issue` đứng trước Luật 2 `Low Conversion`).
