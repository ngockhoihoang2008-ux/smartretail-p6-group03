# T08 – printReport()

- **Người làm:** Long (`adamnguyen443-byte`)
- **Reviewer:** Bảo (`lngqb-1107`)
- **File code:** `src/main.cpp` (đoạn `// === T08: printReport ===`)

## 1. Mô tả

### printReport(days, idx)
- Đầu vào: `days` là danh sách ngày có dữ liệu hợp lệ của 1 cửa hàng, đã sắp xếp tăng dần theo ngày (kết quả của `filterByStore`); `idx` là vị trí của ngày cần in báo cáo (kết quả của `findDay` hoặc ngày cuối cùng).
- Đầu ra: in ra `cout` 3 phần theo đúng thứ tự ở mục 6 đề bài:
  - `DAILY STORE REPORT`: visitors, orders, Conversion (%, hoặc `n/a`), Revenue (triệu VND), Target Achievement (%), Stock-out; mỗi chỉ số kèm giá trị ngày trước và mức tăng/giảm (điểm %); dòng `Compared with` là ngày có dữ liệu liền trước.
  - `ALERTS`: danh sách cảnh báo do `evaluateDay()` trả về (đã sắp HIGH trước MEDIUM).
  - `RECOMMENDED ACTIONS`: mỗi cảnh báo 1 hành động, trạng thái luôn là `PENDING` (chương trình không tự duyệt), cuối cùng in tổng số hành động chờ duyệt.
- Ý nghĩa: gom kết quả của T06 (`evaluateDay`) và T07 (`previousDay`, `computeKPI`) thành báo cáo ngày cho quản lý.

### printChange(current, previous) (hàm phụ)
- In phần `(previous X%, up/down Y pts)`. Mức chênh được tính trên 2 giá trị đã làm tròn 2 chữ số, để số in ra khớp với phép trừ 2 số đang hiển thị; bằng nhau thì in `no change`.

## 2. Flowchart

![printReport](T08-printReport.drawio.png)

## 3. Pseudocode

```
hàm printChange(current, previous):
    diff = làm tròn 2 chữ số(current) - làm tròn 2 chữ số(previous)
    in " (previous " + previous + "%, "
    nếu diff > 0 thì in "up " + diff + " pts)"
    ngược lại nếu diff < 0 thì in "down " + (-diff) + " pts)"
    ngược lại in "no change)"
kết thúc hàm

hàm printReport(days, idx):
    d = days[idx]
    computeKPI(d, conversion, hasConversion, target)
    prev = previousDay(days, idx)
    nếu prev != -1 thì
        computeKPI(days[prev], prevConversion, prevHasConversion, prevTarget)

    in "DAILY STORE REPORT - " + d.store_id + " " + d.date, dòng gạch ngang
    in "Visitors: " + d.visitors + "   Orders: " + d.orders

    nếu hasConversion = false thì
        in "Conversion Rate : n/a"            // visitors = 0, không chia
        nếu prev != -1 thì in "(previous " + (prevConversion hoặc n/a) + ")"
    ngược lại
        in "Conversion Rate : " + conversion + "%"
        nếu prev != -1 thì
            nếu prevHasConversion thì printChange(conversion, prevConversion)
            ngược lại in "(previous n/a)"

    in "Revenue : " + d.revenue / 1 000 000 (1 chữ số thập phân) + "M VND"
    in "Target Achievement : " + target + "%"
    nếu prev != -1 thì printChange(target, prevTarget)
    in "Stock-out Products : " + d.stockout_products (+ "(previous ...)" nếu có prev)
    in "Compared with : " + (days[prev].date nếu có prev, ngược lại "none (no earlier data)")

    alerts = evaluateDay(d)
    in "ALERTS"
    nếu alerts rỗng thì in "No alerts"
    với mỗi alert: in "[HIGH]" nếu severity = 3, ngược lại "[MEDIUM]"; rồi type, detail

    in "RECOMMENDED ACTIONS        Approval"
    nếu alerts rỗng thì in "No actions"
    với i = 1..số alert: in i + ". " + action + "   PENDING"
    in "Waiting for manager approval: " + số alert
kết thúc hàm
```

## 4. Giả định

- `days` đã được `filterByStore()` (T05) lọc theo cửa hàng và sắp tăng dần, `idx` hợp lệ (`main()` – T10 đã kiểm tra `findDay() != -1` trước khi gọi).
- Tỷ lệ in bằng `fixed` + `setprecision(2)`; doanh thu in theo triệu VND với 1 chữ số thập phân (`71000000` → `71.0M VND`) như đầu ra mẫu.
- Không có ngày trước (ngày đầu tiên của cửa hàng): không in phần `(previous ...)`, dòng `Compared with` in `none (no earlier data)`.
- Ngày đang xét hoặc ngày trước có `visitors = 0`: Conversion in `n/a`, không tính mức tăng/giảm conversion.
- Hành động luôn ở trạng thái `PENDING`, chương trình không bao giờ in `APPROVED`.

## 5. Kết quả chạy thử

`data/sample S001 2026-08-21` (so với mục 6 đề bài: đúng số và thứ tự):

```
DAILY STORE REPORT - S001 2026-08-21
--------------------------------
Visitors: 180   Orders: 27
Conversion Rate    : 15.00% (previous 20.67%, down 5.67 pts)
Revenue            : 71.0M VND
Target Achievement : 71.00% (previous 82.50%, down 11.50 pts)
Stock-out Products : 5 (previous 3)
Compared with      : 2026-08-20

ALERTS
[HIGH]   Inventory Issue      5 products out of stock
[HIGH]   Low Conversion       15.00% < threshold 20%
[MEDIUM] Sales Below Target   71.00% < threshold 80%

RECOMMENDED ACTIONS                     Approval
1. Check and restock shelves            PENDING
2. Review customer engagement           PENDING
3. Add staff support                    PENDING
Waiting for manager approval: 3
```
