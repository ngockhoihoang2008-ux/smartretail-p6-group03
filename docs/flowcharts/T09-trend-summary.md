# T09 – In bảng xu hướng mọi ngày (`TREND`) & thống kê tổng kết (`SUMMARY`)

- **Người làm:** Nguyễn Quốc Bảo (`lngqb-1107`)
- **Reviewer:** Nguyễn Thu Hiền (`thuhiennguyen27108-netizen`)
- **File code:** `src/main.cpp` (đoạn `// === T09: printTrend & printSummary ===`)

---

## 1. Mô tả (Input / Output)

| Hàm | Đầu vào | Đầu ra / Tác dụng | Ý nghĩa |
| :--- | :--- | :--- | :--- |
| `buildAlertCode(alerts)` | `alerts` (`const vector<Alert>&`): danh sách cảnh báo đã sắp xếp của 1 ngày | Chuỗi chữ cái đầu các mức cảnh báo (ví dụ `"HHM"`, `"HM"`, hoặc `"-"` nếu không có cảnh báo) | Tạo cột `Alerts` trong bảng `TREND` |
| `hasHighAlert(alerts)` | `alerts` (`const vector<Alert>&`) | `true` nếu ngày đó có ít nhất 1 cảnh báo `HIGH` (`severity == 3`), ngược lại `false` | Đếm số ngày có cảnh báo `HIGH` trong `SUMMARY` |
| `printTrend(days)` | `days` (`const vector<DayRecord>&`): danh sách ngày hợp lệ đã sắp xếp tăng dần của 1 cửa hàng | In bảng `TREND - <store_id> (<n> days)` ra `stdout` | Hiển thị `Date`, `Conv` (`%` hoặc `n/a`), `Target` (`%`), `Stockout` và `Alerts` của mọi ngày |
| `printSummary(days)` | `days` (`const vector<DayRecord>&`) | In phần `SUMMARY` dưới bảng `TREND` ra `stdout` | Thống kê `Days with HIGH alerts`, `Lowest conversion` (bỏ qua ngày `n/a`) và `Longest alert streak` |

---

## 2. Flowchart

### 2.1. In bảng xu hướng – `printTrend(days)`

![Flowchart T09 printTrend](T09-printTrend.drawio.png)

### 2.2. In phần tổng kết – `printSummary(days)`

![Flowchart T09 printSummary](T09-printSummary.drawio.png)

### 2.3. Hàm phụ tạo chuỗi mã cảnh báo – `buildAlertCode(alerts)`

![Flowchart T09 buildAlertCode](T09-buildAlertCode.drawio.png)

### 2.4. Hàm phụ kiểm tra cảnh báo mức HIGH – `hasHighAlert(alerts)`

![Flowchart T09 hasHighAlert](T09-hasHighAlert.drawio.png)

---

## 3. Pseudocode

```text
FUNCTION buildAlertCode(alerts):
    IF alerts.empty() THEN
        RETURN "-"
    alertCode <- ""
    FOR k <- 0 TO alerts.size() - 1 DO
        IF alerts[k].severity == 3 THEN
            alertCode <- alertCode + "H"
        ELSE
            alertCode <- alertCode + "M"
    RETURN alertCode

FUNCTION hasHighAlert(alerts):
    FOR k <- 0 TO alerts.size() - 1 DO
        IF alerts[k].severity == 3 THEN
            RETURN true
    RETURN false

FUNCTION printTrend(days):
    IF days.empty() THEN
        RETURN
    PRINT "TREND - ", days[0].store_id, " (", days.size(), " days)"
    PRINT "Date         Conv     Target   Stockout  Alerts"
    FOR i <- 0 TO days.size() - 1 DO
        CALL computeKPI(days[i], conversion, hasConversion, target)
        alerts    <- evaluateDay(days[i])
        alertCode <- buildAlertCode(alerts)
        IF hasConversion THEN
            PRINT days[i].date, conversion (2 decimals + "%"), target (2 decimals + "%"), days[i].stockout_products, alertCode
        ELSE
            PRINT days[i].date, "n/a", target (2 decimals + "%"), days[i].stockout_products, alertCode

FUNCTION printSummary(days):
    IF days.empty() THEN
        RETURN
    n <- days.size()
    highAlertDays <- 0
    hasMinConv <- false; minConv <- 0.0; minConvDate <- ""
    curStreak <- 0; curStart <- 0
    bestStreak <- 0; bestStart <- 0; bestEnd <- 0

    FOR i <- 0 TO n - 1 DO
        CALL computeKPI(days[i], conversion, hasConversion, target)
        alerts <- evaluateDay(days[i])

        IF hasHighAlert(alerts) THEN
            highAlertDays <- highAlertDays + 1

        IF hasConversion AND (NOT hasMinConv OR conversion < minConv) THEN
            hasMinConv  <- true
            minConv     <- conversion
            minConvDate <- days[i].date

        IF NOT alerts.empty() THEN
            IF curStreak == 0 THEN
                curStart <- i
            curStreak <- curStreak + 1
            IF curStreak > bestStreak THEN
                bestStreak <- curStreak
                bestStart  <- curStart
                bestEnd    <- i
        ELSE
            curStreak <- 0

    PRINT "SUMMARY"
    PRINT "Days with HIGH alerts : ", highAlertDays, "/", n
    IF hasMinConv THEN
        PRINT "Lowest conversion     : ", minConvDate, " (", minConv, "%)"
    ELSE
        PRINT "Lowest conversion     : n/a"

    IF bestStreak > 0 THEN
        PRINT "Longest alert streak  : ", bestStreak, " days (", days[bestStart].date, " -> ", days[bestEnd].date, ")"
    ELSE
        PRINT "Longest alert streak  : 0 days"
```

---

## 4. Lưu ý biên và bẫy dữ liệu đã xử lý

- **Cửa hàng đóng cửa (`visitors == 0` – `TC06` & `edge/dirty`):**
  - Trong `printTrend`: `hasConversion == false` nên in `n/a`, không chia cho `0`.
  - Trong `printSummary`: chỉ xét `hasConversion == true` khi tìm `Lowest conversion`, nên ngày đóng cửa không bao giờ bị chọn nhầm làm conversion thấp nhất; nếu toàn bộ các ngày của cửa hàng đều đóng cửa (`hasMinConv == false`) thì in `n/a`.
- **Chuỗi cảnh báo dài nhất nối qua ngày khuyết dữ liệu (`TC03`):**
  - `curStreak` đếm trên các phần tử liên tiếp của `days` (các ngày có dữ liệu hợp lệ đã sắp xếp tăng dần), nên khi thiếu ngày trên lịch (như `S002` khuyết `2026-08-18`), chuỗi cảnh báo vẫn nối đúng từ `2026-08-17` sang `2026-08-19`.
- **Ưu tiên chuỗi xuất hiện trước khi hòa độ dài:**
  - Dùng phép so sánh ngặt `curStreak > bestStreak` (không dùng `>=`), đảm bảo nếu có 2 chuỗi cảnh báo dài bằng nhau thì giữ chuỗi xuất hiện sớm hơn (ví dụ `S002` trên `data/full` có hai chuỗi 4 ngày `08-16 -> 08-20` và `08-22 -> 08-25`, kết quả giữ đúng `2026-08-16 -> 2026-08-20`).
