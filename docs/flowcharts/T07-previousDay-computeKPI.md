# T07 – previousDay() & computeKPI()

- **Người làm:** Long (`adamnguyen443-byte`)
- **Reviewer:** Khôi
- **File code:** `src/main.cpp` (đoạn `// === T07: previousDay, computeKPI ===`)

## 1. Mô tả

### previousDay(days, idx)
- Đầu vào: "days" là danh sách ngày có dữ liệu hợp lệ của cửa hàng, đã được xếp theo thứ tự từ cũ đến mới; "idx" là vị trí của ngày được chọn.
- Đầu ra: vị trí của ngày có dữ liệu liền trước, hoặc -1 nếu không có.
- Ý nghĩa: dùng để so sánh sự tăng giảm của các ngày với nhau.

### computeKPI(d, conversion, hasConversion, target)
- Đầu vào: d là dữ liệu của 1 ngày trong file, chứa thông tin về cửa hàng như cửa hàng nào, vào ngày mấy, có bao nhiêu khách vào, có bao nhiêu đơn hàng, doanh thu được bao nhiêu, doanh thu mục tiêu, số sản phẩm hết hàng.
- Đầu ra:
  - conversion: tỉ lệ khách hàng có mua hàng trong ngày, tính theo công thức: (số đơn hàng / số khách vào) * 100
  - hasConversion: kiểm tra xem có tính được conversion không. Được thì TRUE, không được thì FALSE (FALSE là trường hợp không có khách).
  - target: doanh thu đạt bao nhiêu % so với chỉ tiêu, tính bằng cách: (tiền bán được / tiền mục tiêu) * 100
- Ý nghĩa: tính 2 chỉ số KPI của 1 ngày để in báo cáo và so sánh với ngày trước.

## 2. Flowchart

### previousDay
![previousDay](../images/T07-previousDay.png)

### computeKPI
![computeKPI](../images/T07-computeKPI.png)

## 3. Pseudocode

### previousDay
```
hàm previousDay(days, idx):
    nếu idx > 0 và idx < số phần tử của days thì
        trả về idx - 1
    ngược lại
        trả về -1
kết thúc hàm
```

### computeKPI
```
hàm computeKPI(d, conversion, hasConversion, target):
    nếu d.visitors > 0 thì
        hasConversion = true
        conversion = d.orders / d.visitors * 100
    ngược lại
        hasConversion = false
        conversion = 0
    target = d.revenue / d.target_revenue * 100
kết thúc hàm
```
